#include <EEPROM.h>
#include <math.h>

// ============================================================
// COLOR PIPETTE — TCS3200 + Arduino Uno + Passive Buzzer
//
// Color:
//   TCS3200 -> calibrated RGB -> HSV
//
// Sonification:
//   Hue        -> Pitch
//   Value      -> Tone duration
//   Saturation -> Silence gap
//
// Buzzer:
//   Passive buzzer on D9
// ============================================================


// ------------------------------------------------------------
// PIN ASSIGNMENT
// ------------------------------------------------------------

const uint8_t PIN_S0  = 4;
const uint8_t PIN_S1  = 5;
const uint8_t PIN_S2  = 6;
const uint8_t PIN_S3  = 7;

const uint8_t PIN_OUT = 8;

const uint8_t PIN_BUZZER = 9;


// ------------------------------------------------------------
// SONIFICATION PARAMETERS
// 여기 값만 바꾸면 소리 규칙을 쉽게 조절할 수 있습니다.
// ------------------------------------------------------------

// Hue -> Pitch
const float PITCH_RED_HZ    = 220.0;   // 낮은 음
const float PITCH_VIOLET_HZ = 880.0;   // 높은 음

// Value -> Tone duration
const unsigned int DURATION_DARK_MS   = 120;
const unsigned int DURATION_BRIGHT_MS = 900;

// Saturation -> Silence gap
const unsigned int GAP_HIGH_SAT_MS = 100;
const unsigned int GAP_LOW_SAT_MS  = 1200;

// 너무 낮은 채도에서는 Hue가 사실상 무의미하므로
// 이전 Hue를 유지하는 기준
const float MIN_SAT_FOR_VALID_HUE = 0.06;


// ------------------------------------------------------------
// TCS3200 MEASUREMENT PARAMETERS
// ------------------------------------------------------------

const uint8_t MEDIAN_SAMPLES = 5;

// pulseIn timeout
// 정상 측정값은 보통 이보다 훨씬 짧습니다.
const unsigned long PULSE_TIMEOUT_US = 5000UL;


// ------------------------------------------------------------
// CALIBRATION DATA
// ------------------------------------------------------------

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

const uint32_t CAL_MAGIC = 0x43504950;  // "CPIP"

bool whiteReady = false;
bool blackReady = false;


// ------------------------------------------------------------
// CURRENT COLOR / SOUND STATE
// ------------------------------------------------------------

float lastValidHue = 0.0;

bool soundEnabled = true;
bool tonePlaying = false;

unsigned long toneStopTime = 0;
unsigned long nextToneTime = 0;

unsigned long lastDebugPrint = 0;


// ============================================================
// SETUP
// ============================================================

void setup() {

  pinMode(PIN_S0, OUTPUT);
  pinMode(PIN_S1, OUTPUT);
  pinMode(PIN_S2, OUTPUT);
  pinMode(PIN_S3, OUTPUT);

  pinMode(PIN_OUT, INPUT);

  pinMode(PIN_BUZZER, OUTPUT);


  // TCS3200 output frequency scaling = 20%
  //
  // S0 = HIGH
  // S1 = LOW
  //
  // 이 정도가 Arduino Uno에서 안정적으로 측정하기 좋습니다.

  digitalWrite(PIN_S0, HIGH);
  digitalWrite(PIN_S1, LOW);


  Serial.begin(115200);

  delay(500);


  // EEPROM에서 이전 calibration 불러오기

  EEPROM.get(0, cal);

  if (cal.magic == CAL_MAGIC) {

    whiteReady = true;
    blackReady = true;

    Serial.println();
    Serial.println("======================================");
    Serial.println(" COLOR PIPETTE");
    Serial.println(" Calibration loaded from EEPROM");
    Serial.println("======================================");

    printCalibration();

  } else {

    Serial.println();
    Serial.println("======================================");
    Serial.println(" COLOR PIPETTE — CALIBRATION REQUIRED");
    Serial.println("======================================");

    Serial.println();
    Serial.println("1. WHITE surface -> type W");
    Serial.println("2. BLACK surface -> type B");
    Serial.println();

    Serial.println("Keep distance constant (~1 cm).");
  }


  Serial.println();
  Serial.println("Commands:");
  Serial.println("W = calibrate WHITE");
  Serial.println("B = calibrate BLACK");
  Serial.println("P = print calibration");
  Serial.println("M = mute / unmute");
  Serial.println("X = erase calibration");
  Serial.println();
}


// ============================================================
// SENSOR READING
// ============================================================


// ------------------------------------------------------------
// Median measurement for one TCS3200 filter
// ------------------------------------------------------------

unsigned long readMedianPulse(
  bool s2State,
  bool s3State
) {

  digitalWrite(PIN_S2, s2State);
  digitalWrite(PIN_S3, s3State);

  // filter switching stabilization
  delay(2);


  unsigned long values[MEDIAN_SAMPLES];

  uint8_t validCount = 0;


  for (uint8_t i = 0; i < MEDIAN_SAMPLES; i++) {

    unsigned long p =
      pulseIn(
        PIN_OUT,
        LOW,
        PULSE_TIMEOUT_US
      );


    if (p > 0) {

      values[validCount] = p;
      validCount++;
    }
  }


  if (validCount == 0) {

    return 0;
  }


  // sort
  for (uint8_t i = 0; i < validCount - 1; i++) {

    for (uint8_t j = i + 1; j < validCount; j++) {

      if (values[j] < values[i]) {

        unsigned long temp = values[i];

        values[i] = values[j];
        values[j] = temp;
      }
    }
  }


  // median
  return values[validCount / 2];
}


// ------------------------------------------------------------
// Read raw R / G / B pulse widths
//
// TCS3200 filter truth table:
//
// S2 LOW  S3 LOW  -> RED
// S2 LOW  S3 HIGH -> BLUE
// S2 HIGH S3 HIGH -> GREEN
//
// 주의:
// pulse width가 작을수록 해당 색 반사가 강합니다.
// ------------------------------------------------------------

bool readRawRGB(
  unsigned long &r,
  unsigned long &g,
  unsigned long &b
) {

  r = readMedianPulse(LOW, LOW);

  b = readMedianPulse(LOW, HIGH);

  g = readMedianPulse(HIGH, HIGH);


  if (
    r == 0 ||
    g == 0 ||
    b == 0
  ) {

    return false;
  }


  return true;
}


// ============================================================
// CALIBRATION
// ============================================================


// ------------------------------------------------------------
// 여러 번 측정하여 reference 평균
// ------------------------------------------------------------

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


// ------------------------------------------------------------
// Raw pulse -> calibrated 0~255 RGB intensity
//
// white = strong reflection = short pulse
// black = weak reflection   = long pulse
// ------------------------------------------------------------

float pulseToRGB(
  unsigned long raw,
  unsigned long whiteValue,
  unsigned long blackValue
) {

  if (blackValue <= whiteValue + 1) {

    return 0.0;
  }


  float result =
    255.0 *
    (
      (float)blackValue -
      (float)raw
    )
    /
    (
      (float)blackValue -
      (float)whiteValue
    );


  if (result < 0.0) {

    result = 0.0;
  }


  if (result > 255.0) {

    result = 255.0;
  }


  return result;
}


// ------------------------------------------------------------
// Save calibration
// ------------------------------------------------------------

void saveCalibration() {

  if (!whiteReady || !blackReady) {

    return;
  }


  cal.magic = CAL_MAGIC;

  EEPROM.put(0, cal);


  Serial.println();
  Serial.println("Calibration saved to EEPROM.");
}


// ------------------------------------------------------------
// Print calibration
// ------------------------------------------------------------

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
}


// ============================================================
// RGB -> HSV
// ============================================================

void rgbToHSV(
  float r255,
  float g255,
  float b255,
  float &h,
  float &s,
  float &v
) {

  float r = r255 / 255.0;
  float g = g255 / 255.0;
  float b = b255 / 255.0;


  float maxC = max(
    r,
    max(g, b)
  );

  float minC = min(
    r,
    min(g, b)
  );


  float delta = maxC - minC;


  // Value
  v = maxC;


  // Saturation
  if (maxC <= 0.0001) {

    s = 0.0;

  } else {

    s = delta / maxC;
  }


  // Hue
  if (delta <= 0.0001) {

    // grayscale:
    // Hue has no physical meaning

    h = lastValidHue;

    return;
  }


  if (maxC == r) {

    h =
      60.0 *
      fmod(
        ((g - b) / delta),
        6.0
      );

  } else if (maxC == g) {

    h =
      60.0 *
      (
        ((b - r) / delta) +
        2.0
      );

  } else {

    h =
      60.0 *
      (
        ((r - g) / delta) +
        4.0
      );
  }


  if (h < 0.0) {

    h += 360.0;
  }


  // Low saturation colors have unstable Hue.
  // Keep the previous meaningful hue.

  if (s >= MIN_SAT_FOR_VALID_HUE) {

    lastValidHue = h;

  } else {

    h = lastValidHue;
  }
}


// ============================================================
// HSV -> SOUND
// ============================================================


// ------------------------------------------------------------
// HUE -> PITCH
//
// Red    ≈ low pitch
// Violet ≈ high pitch
//
// perceptual/logarithmic pitch mapping
//
// 220 Hz -> 880 Hz
// = two octaves
// ------------------------------------------------------------

float hueToPitch(float hue) {

  float position;


  // spectral-like section:
  // red -> yellow -> green -> cyan -> blue -> violet

  if (hue <= 300.0) {

    position =
      hue / 300.0;

  } else {

    // magenta -> red region
    // return smoothly back toward low pitch

    position =
      (360.0 - hue) / 60.0;
  }


  if (position < 0.0) {

    position = 0.0;
  }


  if (position > 1.0) {

    position = 1.0;
  }


  float ratio =
    PITCH_VIOLET_HZ /
    PITCH_RED_HZ;


  return
    PITCH_RED_HZ *
    pow(ratio, position);
}


// ------------------------------------------------------------
// VALUE -> DURATION
//
// dark   -> short
// bright -> long
// ------------------------------------------------------------

unsigned int valueToDuration(float v) {

  v = constrain(v, 0.0, 1.0);


  return
    DURATION_DARK_MS +
    (unsigned int)(
      v *
      (
        DURATION_BRIGHT_MS -
        DURATION_DARK_MS
      )
    );
}


// ------------------------------------------------------------
// SATURATION -> GAP
//
// high saturation -> narrow gap
// low saturation  -> wide gap
// ------------------------------------------------------------

unsigned int saturationToGap(float s) {

  s = constrain(s, 0.0, 1.0);


  return
    GAP_LOW_SAT_MS -
    (unsigned int)(
      s *
      (
        GAP_LOW_SAT_MS -
        GAP_HIGH_SAT_MS
      )
    );
}


// ============================================================
// SERIAL COMMAND HANDLER
// ============================================================

void handleCommands() {

  if (!Serial.available()) {

    return;
  }


  char c = Serial.read();


  // ----------------------------------------------------------
  // WHITE calibration
  // ----------------------------------------------------------

  if (c == 'W' || c == 'w') {

    Serial.println();
    Serial.println("WHITE calibration...");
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


      saveCalibration();

    } else {

      Serial.println("WHITE calibration FAILED");
    }
  }


  // ----------------------------------------------------------
  // BLACK calibration
  // ----------------------------------------------------------

  else if (c == 'B' || c == 'b') {

    Serial.println();
    Serial.println("BLACK calibration...");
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


      saveCalibration();

    } else {

      Serial.println("BLACK calibration FAILED");
    }
  }


  // ----------------------------------------------------------
  // Print calibration
  // ----------------------------------------------------------

  else if (c == 'P' || c == 'p') {

    printCalibration();
  }


  // ----------------------------------------------------------
  // Mute / Unmute
  // ----------------------------------------------------------

  else if (c == 'M' || c == 'm') {

    soundEnabled = !soundEnabled;


    if (!soundEnabled) {

      noTone(PIN_BUZZER);

      tonePlaying = false;

      Serial.println("SOUND: OFF");

    } else {

      Serial.println("SOUND: ON");
    }
  }


  // ----------------------------------------------------------
  // Delete calibration
  // ----------------------------------------------------------

  else if (c == 'X' || c == 'x') {

    CalibrationData emptyData = {};

    EEPROM.put(0, emptyData);


    cal = emptyData;

    whiteReady = false;
    blackReady = false;


    noTone(PIN_BUZZER);

    tonePlaying = false;


    Serial.println();
    Serial.println("Calibration erased.");
    Serial.println("Calibrate WHITE and BLACK again.");
  }
}


// ============================================================
// MAIN LOOP
// ============================================================

void loop() {

  handleCommands();


  // ----------------------------------------------------------
  // Read sensor
  // ----------------------------------------------------------

  unsigned long rawR;
  unsigned long rawG;
  unsigned long rawB;


  if (
    !readRawRGB(
      rawR,
      rawG,
      rawB
    )
  ) {

    noTone(PIN_BUZZER);

    tonePlaying = false;


    if (
      millis() -
      lastDebugPrint >
      500
    ) {

      Serial.println("SIGNAL LOST");

      lastDebugPrint =
        millis();
    }


    return;
  }


  // ----------------------------------------------------------
  // Before calibration:
  // show RAW values only
  // ----------------------------------------------------------

  if (
    !whiteReady ||
    !blackReady
  ) {

    noTone(PIN_BUZZER);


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


      lastDebugPrint =
        millis();
    }


    return;
  }


  // ----------------------------------------------------------
  // Raw -> calibrated RGB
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
  // RGB -> HSV
  // ----------------------------------------------------------

  float H;
  float S;
  float V;


  rgbToHSV(
    R,
    G,
    B,
    H,
    S,
    V
  );


  // ----------------------------------------------------------
  // HSV -> sound parameters
  // ----------------------------------------------------------

  float pitchFloat =
    hueToPitch(H);


  unsigned int pitchHz =
    (unsigned int)(
      pitchFloat + 0.5
    );


  unsigned int durationMs =
    valueToDuration(V);


  unsigned int gapMs =
    saturationToGap(S);


  // ----------------------------------------------------------
  // REAL-TIME BUZZER STATE MACHINE
  //
  // Blocking delay()를 사용하지 않으므로
  // 소리를 내면서도 센서 측정은 계속됩니다.
  // ----------------------------------------------------------

  unsigned long now =
    millis();


  if (soundEnabled) {

    // currently playing
    if (tonePlaying) {

      if (
        (long)(
          now -
          toneStopTime
        ) >= 0
      ) {

        noTone(PIN_BUZZER);

        tonePlaying = false;

        nextToneTime =
          now +
          gapMs;
      }

    } else {

      // waiting for next note
      if (
        (long)(
          now -
          nextToneTime
        ) >= 0
      ) {

        tone(
          PIN_BUZZER,
          pitchHz
        );


        tonePlaying = true;

        toneStopTime =
          now +
          durationMs;
      }
    }

  } else {

    noTone(PIN_BUZZER);

    tonePlaying = false;
  }


  // ----------------------------------------------------------
  // DEBUG OUTPUT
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


    Serial.print("HSV(");

    Serial.print(H, 1);
    Serial.print("deg, ");

    Serial.print(S * 100.0, 1);
    Serial.print("%, ");

    Serial.print(V * 100.0, 1);
    Serial.print("%)  ");


    Serial.print("PITCH=");
    Serial.print(pitchHz);
    Serial.print("Hz  ");


    Serial.print("DURATION=");
    Serial.print(durationMs);
    Serial.print("ms  ");


    Serial.print("GAP=");
    Serial.print(gapMs);
    Serial.println("ms");


    lastDebugPrint =
      millis();
  }
}
