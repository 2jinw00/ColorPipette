#pragma once
// ONLY classic ATmega328P Uno R3 / Nano (5 V, 16 MHz). Not Uno R4 / Nano Every / ESP32.
// Both approved audio assemblies use this pin assignment:
// (A) SparkFun Musical Instrument Shield DEV-10587 (not a DIN-only MIDI Shield)
// (B) Adafruit VS1053 breakout PID 1381 v2/v4, with GPIO0=GND and GPIO1=its 3V3.
const uint8_t MIDI_TX=3, MIDI_UNUSED_RX=2, AUDIO_RESET=4;
const uint8_t SENSOR_OUT=5, SENSOR_S0=6, SENSOR_S1=7, SENSOR_S2=8, SENSOR_S3=9;
const uint8_t BUTTON_SAMPLE=A0, BUTTON_REFERENCE=A1, BUTTON_MUTE=A2;
const uint16_t GATE_MS=40, SOUND_MS=500, PERIOD_MS=750;
const float MASTER_GAIN=.60f;
// Per-instrument amplitude trims: measure before psychophysics. They start at unity.
const float INSTRUMENT_TRIM[2][6]={{1,1,1,1,1,1},{1,1,1,1,1,1}};
const float DRUM_TRIM=1;
// Linear sensor-space 3x4 transform AFTER black/white normalization, BEFORE sRGB encoding.
// Identity is a rough sensor proxy, not a colorimetric calibration.
const float COLOR_MATRIX[3][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0}};
const bool ENCODE_SENSOR_SRGB=true;
