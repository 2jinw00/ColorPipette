#include <EEPROM.h>
#include <SoftwareSerial.h>
#include <math.h>

// ============================================================
// COLOR PIPETTE — HSL + SELECTABLE HUE MAPPING + MIDI
//
// Hardware:
//   TCS3200
//   Arduino Uno
//   SparkFun Musical Instrument Shield (VS1053)
//
// Color:
//   TCS3200 -> calibrated RGB -> HSL
//
// Sonification:
//   H (Hue)        -> MIDI pitch
//   L (Lightness)  -> note duration
//   S (Saturation) -> silent gap between notes
//
// IMPORTANT:
//   Startup does NOT sonify automatically.
//   Type S = SINGLE-CYCLE hue mapping
//   Type D = DOUBLE-CYCLE hue mapping
// ============================================================


// ============================================================
// PIN ASSIGNMENT
// ============================================================

// Musical Instrument Shield
const uint8_t PIN_MIDI_RX_UNUSED = 2;
const uint8_t PIN_MIDI_TX        = 3;
const uint8_t PIN_MIDI_RESET     = 4;

// TCS3200
const uint8_t PIN_S0  = 5;
const uint8_t PIN_S1  = 6;
const uint8_t PIN_S2  = 7;
const uint8_t PIN_S3  = 8;
const uint8_t PIN_OUT = 9;


// ============================================================
// MIDI CONFIG
// ============================================================

SoftwareSerial midiSerial(PIN_MIDI_RX_UNUSED, PIN_MIDI_TX);

const uint8_t MIDI_CHANNEL    = 0;    // MIDI channel 1
const uint8_t MIDI_INSTRUMENT = 0;    // Acoustic Grand Piano
const uint8_t MIDI_VELOCITY   = 100;
const uint8_t MIDI_VOLUME     = 110;

// Common pitch span for BOTH hue modes:
// A3 (57) -> A5 (81) = 2 octaves
const uint8_t MIDI_NOTE_LOW  = 57;
const uint8_t MIDI_NOTE_HIGH = 81;


// ============================================================
// TEMPORAL SONIFICATION PARAMETERS
// ============================================================

// Lightness -> tone duration
// Literature-informed range:
//   dark  -> 100 ms
//   light -> 870 ms
const unsigned int DURATION_DARK_MS  = 100;
const unsigned int DURATION_LIGHT_MS = 870;

// Saturation -> SILENT GAP after each note
// Literature-informed range:
//   high saturation -> 300 ms
//   low saturation  -> 900 ms
const unsigned int GAP_HIGH_SAT_MS = 300;
const unsigned int GAP_LOW_SAT_MS  = 900;

// Hue becomes unstable close to gray.
const float MIN_SAT_FOR_VALID_HUE = 0.06;


// ============================================================
// TCS3200 SETTINGS
// ============================================================

const uint8_t MEDIAN_SAMPLES = 5;
const unsigned long PULSE_TIMEOUT_US = 50000UL;


// ============================================================
// CALIBRATION
// ============================================================

struct CalibrationData {
  uint32_t magic;

  unsigned long whiteR;
  unsigned long whiteG;
  unsigned long whiteB;

  unsigned long blackR;
  unsigned long blackG;
  unsigned long blackB;
};

CalibrationData cal;

// Keep compatible with the previous MIDI version.
const uint32_t CAL_MAGIC = 0x43504D32UL; // "CPM2"

bool whiteReady = false;
bool blackReady = false;


// ============================================================
// HUE MODE
// ============================================================

enum HueMode {
  HUE_MODE_NONE,
  HUE_MODE_SINGLE,
  HUE_MODE_DOUBLE
};

HueMode hueMode = HUE_MODE_NONE;


// ============================================================
// CURRENT STATE
// ============================================================

float lastValidHue = 0.0;

bool soundEnabled = true;
bool notePlaying = false;

uint8_t currentMidiNote = 0;

unsigned long noteStopTime = 0;
unsigned long nextNoteTime = 0;

unsigned long lastDebugPrint = 0;


// ============================================================
// MIDI HELPERS
// ============================================================

void talkMIDI(byte command, byte data1, byte data2) {
  midiSerial.write(command);
  midiSerial.write(data1);

  // Program Change (0xC0) and Channel Pressure (0xD0)
  // are 2-byte MIDI messages.
  if ((command & 0xF0) != 0xC0 &&
      (command & 0xF0) != 0xD0) {
    midiSerial.write(data2);
  }
}

void midiNoteOn(uint8_t note, uint8_t velocity) {
  talkMIDI(
    0x90 | MIDI_CHANNEL,
    note & 0x7F,
    velocity & 0x7F
  );
}

void midiNoteOff(uint8_t note) {
  talkMIDI(
    0x80 | MIDI_CHANNEL,
    note & 0x7F,
    0
  );
}

void stopCurrentNote() {
  if (notePlaying) {
    midiNoteOff(currentMidiNote);
    notePlaying = false;
  }
}

void midiSelfTest() {
  stopCurrentNote();

  Serial.println();
  Serial.println("MIDI TEST: C4 -> G4 -> C5");

  const uint8_t notes[3] = {60, 67, 72};

  for (uint8_t i = 0; i < 3; i++) {
    midiNoteOn(notes[i], 110);
    delay(450);

    midiNoteOff(notes[i]);
    delay(180);
  }

  Serial.println("MIDI TEST END");
  Serial.println();

  nextNoteTime = millis() + 300;
}


// ============================================================
// CALIBRATION HELPERS
// ============================================================

bool calibrationLooksValid() {
  if (!whiteReady || !blackReady) {
    return false;
  }

  // WHITE = stronger reflection = shorter pulse.
  return (
    cal.blackR > cal.whiteR + 2 &&
    cal.blackG > cal.whiteG + 2 &&
    cal.blackB > cal.whiteB + 2
  );
}

void printCalibration() {
  Serial.println();

  Serial.print("WHITE: ");
  Serial.print(cal.whiteR);
  Serial.print(", ");
  Serial.print(cal.whiteG);
  Serial.print(", ");
  Serial.println(cal.whiteB);

  Serial.print("BLACK: ");
  Serial.print(cal.blackR);
  Serial.print(", ");
  Serial.print(cal.blackG);
  Serial.print(", ");
  Serial.println(cal.blackB);

  Serial.print("CALIBRATION STATUS: ");
  Serial.println(
    calibrationLooksValid()
      ? "VALID"
      : "NOT READY / INVALID"
  );

  Serial.println();
}

void saveCalibrationIfValid() {
  if (!calibrationLooksValid()) {
    return;
  }

  cal.magic = CAL_MAGIC;
  EEPROM.put(0, cal);

  Serial.println("Calibration saved to EEPROM.");
}


// ============================================================
// SETUP
// ============================================================

void setup() {
  // --------------------
  // TCS3200
  // --------------------
  pinMode(PIN_S0, OUTPUT);
  pinMode(PIN_S1, OUTPUT);
  pinMode(PIN_S2, OUTPUT);
  pinMode(PIN_S3, OUTPUT);
  pinMode(PIN_OUT, INPUT);

  // TCS3200 output-frequency scaling = 20%
  // S0 HIGH, S1 LOW
  digitalWrite(PIN_S0, HIGH);
  digitalWrite(PIN_S1, LOW);

  // --------------------
  // USB Serial
  // --------------------
  Serial.begin(115200);

  // --------------------
  // MIDI Shield
  // --------------------
  midiSerial.begin(31250);

  pinMode(PIN_MIDI_RESET, OUTPUT);

  digitalWrite(PIN_MIDI_RESET, LOW);
  delay(100);

  digitalWrite(PIN_MIDI_RESET, HIGH);
  delay(200);

  // Channel volume
  talkMIDI(0xB0 | MIDI_CHANNEL, 0x07, MIDI_VOLUME);

  // GM bank
  talkMIDI(0xB0 | MIDI_CHANNEL, 0x00, 0x00);

  // Program 0 = Acoustic Grand Piano
  talkMIDI(0xC0 | MIDI_CHANNEL, MIDI_INSTRUMENT, 0);

  // --------------------
  // Load calibration
  // --------------------
  EEPROM.get(0, cal);

  if (cal.magic == CAL_MAGIC) {
    whiteReady = true;
    blackReady = true;

    if (!calibrationLooksValid()) {
      whiteReady = false;
      blackReady = false;
    }
  }

  // --------------------
  // Startup message
  // --------------------
  Serial.println();
  Serial.println("========================================");
  Serial.println(" COLOR PIPETTE — HSL / MIDI");
  Serial.println("========================================");
  Serial.println();

  Serial.println("PIN MAP:");
  Serial.println("MIDI TX=D3, MIDI RESET=D4");
  Serial.println("TCS S0=D5 S1=D6 S2=D7 S3=D8 OUT=D9");
  Serial.println();

  if (calibrationLooksValid()) {
    Serial.println("Calibration loaded.");
    printCalibration();
  } else {
    Serial.println("CALIBRATION REQUIRED");
    Serial.println("WHITE -> W");
    Serial.println("BLACK -> B");
    Serial.println("Keep sensor distance constant (~1 cm).");
    Serial.println();
  }

  Serial.println("HUE MODE IS NOT SELECTED YET.");
  Serial.println("No automatic sonification at startup.");
  Serial.println();
  Serial.println("S = SINGLE-CYCLE hue mapping");
  Serial.println("    H 0-360 deg sweeps A3-A5 once");
  Serial.println();
  Serial.println("D = DOUBLE-CYCLE hue mapping");
  Serial.println("    H 0-360 deg sweeps A3-A5 twice");
  Serial.println("    reset occurs around H=180 deg");
  Serial.println();

  Serial.println("Other commands:");
  Serial.println("W = calibrate WHITE");
  Serial.println("B = calibrate BLACK");
  Serial.println("P = print calibration");
  Serial.println("M = mute / unmute");
  Serial.println("X = erase calibration");
  Serial.println("T = MIDI audio self-test");
  Serial.println();

  nextNoteTime = millis();
}


// ============================================================
// TCS3200 RAW READING
// ============================================================

unsigned long readMedianPulse(bool s2State, bool s3State) {
  digitalWrite(PIN_S2, s2State);
  digitalWrite(PIN_S3, s3State);

  delay(3);

  // Discard first pulse after filter switching.
  pulseIn(
    PIN_OUT,
    LOW,
    PULSE_TIMEOUT_US
  );

  unsigned long values[MEDIAN_SAMPLES];
  uint8_t count = 0;

  for (uint8_t i = 0; i < MEDIAN_SAMPLES; i++) {
    unsigned long p = pulseIn(
      PIN_OUT,
      LOW,
      PULSE_TIMEOUT_US
    );

    if (p > 0) {
      values[count] = p;
      count++;
    }
  }

  if (count == 0) {
    return 0;
  }

  // Sort for median
  for (uint8_t i = 0; i < count - 1; i++) {
    for (uint8_t j = i + 1; j < count; j++) {
      if (values[j] < values[i]) {
        unsigned long temp = values[i];
        values[i] = values[j];
        values[j] = temp;
      }
    }
  }

  return values[count / 2];
}

bool readRawRGB(
  unsigned long &r,
  unsigned long &g,
  unsigned long &b
) {
  // TCS3200 filter table:
  // LOW,LOW   = RED
  // LOW,HIGH  = BLUE
  // HIGH,HIGH = GREEN

  r = readMedianPulse(LOW, LOW);
  b = readMedianPulse(LOW, HIGH);
  g = readMedianPulse(HIGH, HIGH);

  return (
    r > 0 &&
    g > 0 &&
    b > 0
  );
}


// ============================================================
// REFERENCE CAPTURE
// ============================================================

bool captureReference(
  unsigned long &r,
  unsigned long &g,
  unsigned long &b
) {
  const uint8_t N = 12;

  unsigned long sumR = 0;
  unsigned long sumG = 0;
  unsigned long sumB = 0;

  uint8_t valid = 0;

  for (uint8_t i = 0; i < N; i++) {
    unsigned long rr;
    unsigned long gg;
    unsigned long bb;

    if (readRawRGB(rr, gg, bb)) {
      sumR += rr;
      sumG += gg;
      sumB += bb;
      valid++;
    }

    delay(20);
  }

  if (valid == 0) {
    return false;
  }

  r = sumR / valid;
  g = sumG / valid;
  b = sumB / valid;

  return true;
}


// ============================================================
// RAW PULSE -> CALIBRATED RGB
// ============================================================

float pulseToRGB(
  unsigned long raw,
  unsigned long whiteValue,
  unsigned long blackValue
) {
  if (blackValue <= whiteValue + 1) {
    return 0.0;
  }

  float value =
    255.0 *
    ((float)blackValue - (float)raw) /
    ((float)blackValue - (float)whiteValue);

  if (value < 0.0) {
    value = 0.0;
  }

  if (value > 255.0) {
    value = 255.0;
  }

  return value;
}


// ============================================================
// RGB -> HSL
//
// H = Hue        0..360 deg
// S = Saturation 0..1
// L = Lightness  0..1
// ============================================================

void rgbToHSL(
  float r255,
  float g255,
  float b255,
  float &h,
  float &s,
  float &l
) {
  float r = r255 / 255.0;
  float g = g255 / 255.0;
  float b = b255 / 255.0;

  float maxC = max(r, max(g, b));
  float minC = min(r, min(g, b));

  float delta = maxC - minC;

  // HSL Lightness
  l = (maxC + minC) / 2.0;

  // Grayscale / near-grayscale
  if (delta <= 0.0001) {
    s = 0.0;
    h = lastValidHue;
    return;
  }

  // HSL Saturation
  float denominator =
    1.0 - fabs(2.0 * l - 1.0);

  if (denominator <= 0.0001) {
    s = 0.0;
  } else {
    s = delta / denominator;
  }

  // Hue
  if (maxC == r) {
    h = 60.0 *
        fmod(((g - b) / delta), 6.0);
  }
  else if (maxC == g) {
    h = 60.0 *
        (((b - r) / delta) + 2.0);
  }
  else {
    h = 60.0 *
        (((r - g) / delta) + 4.0);
  }

  if (h < 0.0) {
    h += 360.0;
  }

  // Hue is not stable for very low saturation.
  if (s >= MIN_SAT_FOR_VALID_HUE) {
    lastValidHue = h;
  } else {
    h = lastValidHue;
  }
}


// ============================================================
// HUE -> MIDI
// ============================================================

uint8_t mapPositionToMidi(float position) {
  if (position < 0.0) {
    position = 0.0;
  }

  if (position > 1.0) {
    position = 1.0;
  }

  float noteFloat =
    MIDI_NOTE_LOW +
    position *
    (MIDI_NOTE_HIGH - MIDI_NOTE_LOW);

  int note = (int)(noteFloat + 0.5);

  if (note < MIDI_NOTE_LOW) {
    note = MIDI_NOTE_LOW;
  }

  if (note > MIDI_NOTE_HIGH) {
    note = MIDI_NOTE_HIGH;
  }

  return (uint8_t)note;
}


uint8_t hueToMidiNote(
  float hue,
  HueMode mode
) {
  // Normalize to [0, 360)
  while (hue < 0.0) {
    hue += 360.0;
  }

  while (hue >= 360.0) {
    hue -= 360.0;
  }


  // ----------------------------------------------------------
  // SINGLE-CYCLE MODE
  //
  // Hue 0..360 sweeps the full 2-octave pitch span ONCE.
  //
  // H=0      -> A3
  // H~180    -> A4
  // H~360    -> A5
  // ----------------------------------------------------------

  if (mode == HUE_MODE_SINGLE) {
    float position =
      hue / 360.0;

    return mapPositionToMidi(position);
  }


  // ----------------------------------------------------------
  // DOUBLE-CYCLE MODE
  //
  // Hue 0..360 sweeps the same 2-octave span TWICE.
  //
  // H=0      -> low
  // H~180    -> reset to low
  // H~360    -> second sweep reaches high before wrap
  //
  // Mathematically:
  // phase = (2*H mod 360) / 360
  // ----------------------------------------------------------

  if (mode == HUE_MODE_DOUBLE) {
    float effectiveHue =
      fmod(2.0 * hue, 360.0);

    if (effectiveHue < 0.0) {
      effectiveHue += 360.0;
    }

    float position =
      effectiveHue / 360.0;

    return mapPositionToMidi(position);
  }


  return MIDI_NOTE_LOW;
}


// ============================================================
// LIGHTNESS -> NOTE DURATION
// ============================================================

unsigned int lightnessToDuration(float l) {
  if (l < 0.0) {
    l = 0.0;
  }

  if (l > 1.0) {
    l = 1.0;
  }

  return
    DURATION_DARK_MS +
    (unsigned int)(
      l *
      (DURATION_LIGHT_MS - DURATION_DARK_MS)
    );
}


// ============================================================
// SATURATION -> SILENT GAP
// ============================================================

unsigned int saturationToGap(float s) {
  if (s < 0.0) {
    s = 0.0;
  }

  if (s > 1.0) {
    s = 1.0;
  }

  return
    GAP_LOW_SAT_MS -
    (unsigned int)(
      s *
      (GAP_LOW_SAT_MS - GAP_HIGH_SAT_MS)
    );
}


// ============================================================
// COMMAND HANDLER
// ============================================================

void handleCommands() {
  if (!Serial.available()) {
    return;
  }

  char c = Serial.read();


  // --------------------
  // HUE MODE: SINGLE
  // --------------------
  if (c == 'S' || c == 's') {
    stopCurrentNote();

    hueMode = HUE_MODE_SINGLE;
    nextNoteTime = millis();

    Serial.println();
    Serial.println("HUE MODE = SINGLE-CYCLE");
    Serial.println("0-360 deg -> A3-A5, one sweep");
    Serial.println();
  }


  // --------------------
  // HUE MODE: DOUBLE
  // --------------------
  else if (c == 'D' || c == 'd') {
    stopCurrentNote();

    hueMode = HUE_MODE_DOUBLE;
    nextNoteTime = millis();

    Serial.println();
    Serial.println("HUE MODE = DOUBLE-CYCLE");
    Serial.println("0-360 deg -> A3-A5, two sweeps");
    Serial.println("Pitch sweep resets around H=180 deg.");
    Serial.println();
  }


  // --------------------
  // WHITE
  // --------------------
  else if (c == 'W' || c == 'w') {
    stopCurrentNote();

    Serial.println();
    Serial.println("Capturing WHITE...");
    Serial.println("Keep sensor still.");

    if (
      captureReference(
        cal.whiteR,
        cal.whiteG,
        cal.whiteB
      )
    ) {
      whiteReady = true;

      Serial.print("WHITE = ");
      Serial.print(cal.whiteR);
      Serial.print(",");
      Serial.print(cal.whiteG);
      Serial.print(",");
      Serial.println(cal.whiteB);

      Serial.println("WHITE OK");

      saveCalibrationIfValid();
    }
    else {
      Serial.println(
        "WHITE FAILED: no TCS3200 pulse."
      );
    }
  }


  // --------------------
  // BLACK
  // --------------------
  else if (c == 'B' || c == 'b') {
    stopCurrentNote();

    Serial.println();
    Serial.println("Capturing BLACK...");
    Serial.println("Keep sensor still.");

    if (
      captureReference(
        cal.blackR,
        cal.blackG,
        cal.blackB
      )
    ) {
      blackReady = true;

      Serial.print("BLACK = ");
      Serial.print(cal.blackR);
      Serial.print(",");
      Serial.print(cal.blackG);
      Serial.print(",");
      Serial.println(cal.blackB);

      Serial.println("BLACK OK");

      if (calibrationLooksValid()) {
        saveCalibrationIfValid();
      }
      else {
        Serial.println();
        Serial.println(
          "WARNING: calibration invalid."
        );
        Serial.println(
          "Normally WHITE pulse < BLACK pulse."
        );
      }
    }
    else {
      Serial.println(
        "BLACK FAILED: no TCS3200 pulse."
      );
    }
  }


  // --------------------
  // PRINT
  // --------------------
  else if (c == 'P' || c == 'p') {
    printCalibration();

    Serial.print("HUE MODE: ");

    if (hueMode == HUE_MODE_SINGLE) {
      Serial.println("SINGLE-CYCLE");
    }
    else if (hueMode == HUE_MODE_DOUBLE) {
      Serial.println("DOUBLE-CYCLE");
    }
    else {
      Serial.println("NOT SELECTED");
    }

    Serial.println();
  }


  // --------------------
  // MUTE
  // --------------------
  else if (c == 'M' || c == 'm') {
    soundEnabled = !soundEnabled;

    if (!soundEnabled) {
      stopCurrentNote();
      Serial.println("SOUND OFF");
    }
    else {
      Serial.println("SOUND ON");
      nextNoteTime = millis();
    }
  }


  // --------------------
  // ERASE CALIBRATION
  // --------------------
  else if (c == 'X' || c == 'x') {
    stopCurrentNote();

    CalibrationData blank = {};

    EEPROM.put(0, blank);

    cal = blank;
    whiteReady = false;
    blackReady = false;

    Serial.println();
    Serial.println("Calibration erased.");
    Serial.println("Now perform W then B.");
  }


  // --------------------
  // MIDI TEST
  // --------------------
  else if (c == 'T' || c == 't') {
    midiSelfTest();
  }
}


// ============================================================
// MAIN LOOP
// ============================================================

void loop() {
  handleCommands();


  // ----------------------------------------------------------
  // SENSOR
  // ----------------------------------------------------------

  unsigned long rawR;
  unsigned long rawG;
  unsigned long rawB;

  bool sensorOK =
    readRawRGB(
      rawR,
      rawG,
      rawB
    );


  if (!sensorOK) {
    stopCurrentNote();

    if (
      millis() -
      lastDebugPrint >
      500
    ) {
      Serial.print("SIGNAL LOST  R=");
      Serial.print(rawR);

      Serial.print(" G=");
      Serial.print(rawG);

      Serial.print(" B=");
      Serial.println(rawB);

      lastDebugPrint = millis();
    }

    return;
  }


  // ----------------------------------------------------------
  // BEFORE CALIBRATION
  // ----------------------------------------------------------

  if (!calibrationLooksValid()) {
    stopCurrentNote();

    if (
      millis() -
      lastDebugPrint >
      300
    ) {
      Serial.print("RAW R=");
      Serial.print(rawR);

      Serial.print(" G=");
      Serial.print(rawG);

      Serial.print(" B=");
      Serial.println(rawB);

      lastDebugPrint = millis();
    }

    return;
  }


  // ----------------------------------------------------------
  // RAW -> CALIBRATED RGB
  // ----------------------------------------------------------

  float R =
    pulseToRGB(
      rawR,
      cal.whiteR,
      cal.blackR
    );

  float G =
    pulseToRGB(
      rawG,
      cal.whiteG,
      cal.blackG
    );

  float B =
    pulseToRGB(
      rawB,
      cal.whiteB,
      cal.blackB
    );


  // ----------------------------------------------------------
  // RGB -> HSL
  // ----------------------------------------------------------

  float H;
  float S;
  float L;

  rgbToHSL(
    R,
    G,
    B,
    H,
    S,
    L
  );


  // ----------------------------------------------------------
  // HSL -> SOUND PARAMETERS
  // ----------------------------------------------------------

  uint8_t targetNote =
    hueToMidiNote(
      H,
      hueMode
    );

  unsigned int durationMs =
    lightnessToDuration(L);

  unsigned int gapMs =
    saturationToGap(S);


  // ----------------------------------------------------------
  // SONIFICATION
  // ----------------------------------------------------------

  unsigned long now = millis();

  bool canPlay =
    soundEnabled &&
    hueMode != HUE_MODE_NONE;


  if (canPlay) {
    if (notePlaying) {
      if (
        (long)(
          now -
          noteStopTime
        ) >= 0
      ) {
        midiNoteOff(currentMidiNote);

        notePlaying = false;

        nextNoteTime =
          now +
          gapMs;
      }
    }
    else {
      if (
        (long)(
          now -
          nextNoteTime
        ) >= 0
      ) {
        currentMidiNote =
          targetNote;

        midiNoteOn(
          currentMidiNote,
          MIDI_VELOCITY
        );

        notePlaying = true;

        noteStopTime =
          now +
          durationMs;
      }
    }
  }
  else {
    stopCurrentNote();
  }


  // ----------------------------------------------------------
  // DEBUG
  // ----------------------------------------------------------

  if (
    millis() -
    lastDebugPrint >
    250
  ) {
    Serial.print("RGB(");
    Serial.print((int)R);
    Serial.print(",");
    Serial.print((int)G);
    Serial.print(",");
    Serial.print((int)B);
    Serial.print(")  ");

    Serial.print("HSL(");
    Serial.print(H, 1);
    Serial.print("deg, ");
    Serial.print(S * 100.0, 1);
    Serial.print("%, ");
    Serial.print(L * 100.0, 1);
    Serial.print("%)  ");

    Serial.print("MODE=");

    if (hueMode == HUE_MODE_SINGLE) {
      Serial.print("S");
    }
    else if (hueMode == HUE_MODE_DOUBLE) {
      Serial.print("D");
    }
    else {
      Serial.print("WAIT");
    }

    Serial.print("  MIDI=");

    if (hueMode == HUE_MODE_NONE) {
      Serial.print("-");
    }
    else {
      Serial.print(targetNote);
    }

    Serial.print("  DURATION=");
    Serial.print(durationMs);
    Serial.print("ms");

    Serial.print("  GAP=");
    Serial.print(gapMs);
    Serial.println("ms");

    lastDebugPrint = millis();
  }
}
