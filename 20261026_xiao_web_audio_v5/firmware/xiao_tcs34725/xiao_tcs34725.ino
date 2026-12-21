/* Color Pipette v5.0: Seeed XIAO ESP32-S3 + genuine Adafruit TCS34725 breakout.
 * SDA XIAO D4 (GPIO5), SCL D5 (GPIO6), VIN sensor 3V3, GND shared.
 * Measurement frames: 115200 baud, one JSON per line.
 * Requires Arduino ESP32 board support and Adafruit TCS34725 library (+ BusIO).
 * NOTE: Source code not physically verified against real hardware.
 */
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_TCS34725.h>

static constexpr int PIN_SDA = 5;  // XIAO ESP32S3 D4
static constexpr int PIN_SCL = 6;  // XIAO ESP32S3 D5
static constexpr int PIN_BUTTON = 4; // XIAO D3 -> GND when pressed (optional)
Adafruit_TCS34725 color(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);
uint32_t seqNo=0;

void setup() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  Serial.begin(115200);
  delay(1500);
  Wire.begin(PIN_SDA, PIN_SCL);
  if (!color.begin()) {
    Serial.println("{\"type\":\"error\",\"message\":\"TCS34725 not detected\"}");
    while(true) delay(1000);
  }
}
void loop() {
  uint16_t r=0,g=0,b=0,c=0;
  color.getRawData(&r,&g,&b,&c);
  Serial.printf("{\"type\":\"rgbsample\",\"seq\":%lu,\"ms\":%lu,\"r\":%u,\"g\":%u,\"b\":%u,\"c\":%u,\"pressed\":%s}\n",
    (unsigned long)seqNo++, (unsigned long)millis(), r, g, b, c,
    digitalRead(PIN_BUTTON)==LOW ? "true":"false");
  delay(50); // ~10 samples/s, plus integration-time overhead.
}
