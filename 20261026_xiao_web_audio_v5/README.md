# Color Pipette v5.0 — Named Color / Audio Only / PC Output

**Prototype bundle**: technical specification + functioning dependency-free browser audio demonstrator + starter firmware for Seeed XIAO ESP32-S3 and Adafruit TCS34725.

> IMPORTANT: Browser audio has been implemented with procedural **placeholder timbres**, not real samples or SoundFonts. Hardware sketch is supplied but has **not** been compiled on a connected board or physically tested. Sensor 2-point normalization is an illustration, not reliable colorimetric calibration.

## Quick start

1. Install Python 3 if needed.
2. In the top-level folder run:

   ```bash
   python3 -m http.server 8000 -d web
   ```

3. Open **http://localhost:8000** in desktop Chrome/Edge.
4. Click **사운드 시작**. Change H/S/L sliders and listen through headphones.
5. Toggle color swatch off for blind auditory self-test. Use named-color preset buttons.
6. To connect a sensor: flash `firmware/xiao_tcs34725/xiao_tcs34725.ino` to XIAO with Adafruit TCS34725 Arduino library, close Arduino Serial Monitor, click **Serial 연결** in browser; record black and white calibration frames. Without these calibration frames the sensor will not update HSL.
7. Optional: run JavaScript model tests with Node:

   ```bash
   node --test web/tests/mapping.test.mjs
   ```

## Directory structure

```text
ColorPipette_v5/
├── README.md
├── docs/
│   └── SPEC_KO.md                  # Detailed mapping, rationale, milestones
├── web/
│   ├── index.html                  # Browser interface
│   ├── style.css
│   ├── src/
│   │   ├── mapping.mjs             # Circular named anchors, RGB/HSL, gains
│   │   ├── audio.mjs               # Procedural audio placeholders
│   │   ├── serial.mjs              # USB streaming parser
│   │   └── ui.mjs                  # Slider, compare, logging, calibration
│   └── tests/
│       └── mapping.test.mjs
├── firmware/
│   └── xiao_tcs34725/
│       └── xiao_tcs34725.ino       # Arduino firmware, NDJSON transport
└── hardware/
    ├── BOM.csv                     # Bill of materials without inventing prices
    └── WIRING.md                   # 3.3 V-safe wiring notes
```

## What is implemented now

- 7 Named Color unequal Hue angles: 0°,30°,60°,120°,180°,240°,285°
- Circular interpolation, including Violet→Red segment
- Equal-power anchor crossfade
- Saturation-to-noise continuously varied (placeholder filtered noise)
- Lightness to continuous C4–E5 pitch
- Neutral pitched carrier for grayscale
- Manual slider, named-color quick presets
- USB serial NDJSON sensor client and black/white channel normalization
- Baseline/record/CSV export
- Mapping tests

## Not yet included

- Recorded instrument SoundFont playback or sample-level loudness calibration
- Trained listeners or reliable perceptual discrimination measurements
- Camera/Webcam input
- LED control and ΔE-based calibration
- Button-driven sampling in the web app
- Physically tested / assembled pipette enclosure
- BLE / fully mobile standalone output

## Design decisions

**Hue named anchors:** seven anchors with irregular angular intervals. Cyan added to avoid the 120° green-to-blue gap; indigo excluded because categories overlap; 285° violet is an experimental design value.

**Saturation:** noise stronger as S decreases. At S=0 colored instrument gain becomes 0.

**Lightness:** no haptics or loudness mapping. Audio-only with continuous 16-semitone range; neutral carrier makes black/grey/white sound different even though Hue is undefined at S=0.

**Audio location:** on computer via Web Audio API; physical pipette transports RGBC data only.

## Cautions

- Do not connect 5V I²C signal levels to ESP32-S3 3.3V GPIOs.
- Do not assume browser Web Serial works in Safari; localhost or HTTPS + compatible Chromium browser required.
- Avoid simultaneous Arduino Serial Monitor and browser connection to the same serial port.
- Use approved IRB methods before human participant testing.
