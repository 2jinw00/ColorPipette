# Color Pipette v5 — 하드웨어 결선

## 확정 조합

- 보드: Seeed Studio **XIAO ESP32-S3** (Sense가 아닌 일반형으로 충분)
- 센서: **Adafruit TCS34725 breakout** (정품 보드의 3.3V regulator 및 I2C level shifting 명시)
- 출력: 컴퓨터 USB Serial → Web Audio API → 이어폰
- Audio Only: 진동 액추에이터, 스피커 앰프, DAC, BLE 출력 모두 이번 버전에서는 제외

| XIAO ESP32-S3 | 신호 | TCS34725 breakout |
|---|---|---|
| 3V3 | 전원 | VIN (Adafruit breakout 정품 기준) |
| GND | 공통 그라운드 | GND |
| D4 = GPIO5 | I²C 데이터 | SDA |
| D5 = GPIO6 | I²C 클록 | SCL |
| D3 = GPIO4 (선택) | 사용자 버튼 | 버튼 한쪽, 반대쪽은 GND |
| USB-C | 데이터+전원 | 컴퓨터 USB |

I2C 주소: 0x29. 예시 펌웨어의 `Wire.begin(5,6)`는 ESP32 GPIO 번호를 사용합니다.

**주의:** M5Stack Unit Color(U009)는 공식 문서에서 Grove 커넥터의 전원핀을 5V로 표기합니다. M5Stack을 선택해 XIAO 보드에 직접 연결할 경우 전원과 SDA/SCL pull-up 전압이 무엇인지 회로도를 확인한 뒤 구성해야 합니다. 5V I²C 신호를 XIAO 3.3V GPIO에 직접 연결하지 마십시오. 본 번들 펌웨어는 M5Stack 모듈이 아니라 **Adafruit TCS34725 breakout**을 대상으로 했습니다.

## 작업순서

1. USB-C만 연결하여 시리얼 출력 확인.
2. 전원 분리 후 센서의 VIN/GND/SDA/SCL을 결선.
3. Arduino IDE에서 Adafruit TCS34725 및 Adafruit BusIO 라이브러리를 설치.
4. `firmware/xiao_tcs34725/xiao_tcs34725.ino`를 XIAO에 업로드.
5. 시리얼 모니터(115200)에서 `rgbsample`이 순서대로 나오는지 확인.
6. **시리얼 모니터를 닫은 뒤** Chrome에서 Web Serial 연결.
7. 측정 거리 고정, 흑색·백색 기준 보정, 샘플 모니터링.
8. 불투명 팁 차광 구조를 제작하고 센서–시료 거리를 일정하게 고정.

## 기계적 치수 참고

Adafruit breakout은 약 20 × 20mm, XIAO는 약 21 × 18mm이므로 구체적인 센서 및 배선 배치에 따라 피펫 외관의 최소 단면이 결정됩니다. 케이스는 **팁 부분에 색 센서, 손잡이에 마이크로컨트롤러와 버튼**을 두는 2-part removable shell부터 시작합니다. 표준 마이크로피펫과 동일한 외관/크기를 약속하지 마십시오.

## 핵심 확인사항

- 흑백 보정은 채널별 범위 확장일 뿐 CIE 색차 보정이 아닙니다.
- Sensor `clear` 채널의 포화/조도 이상 감지는 다음 펌웨어 개정에서 추가해야 합니다.
- 점멸/색 변화, 팁 흔들림, 측정 압력, 센서-색표 거리 변화를 로그에 남기는 것이 바람직합니다.
- 현재 예제의 버튼 상태는 전송만 하고 브라우저 측에는 아직 측정 동작으로 연결하지 않았습니다.

References:
- https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/
- https://learn.adafruit.com/adafruit-color-sensors/assembly-and-wiring
- https://www.adafruit.com/product/1334
