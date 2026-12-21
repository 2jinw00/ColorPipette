# Color Pipette v4.2 — Arduino + 제작 의뢰 패키지

2026-10-16 · Uno R3 / Nano classic (ATmega328P, 5V, 16MHz) 전용

이 패키지는 **실행 가능한 Arduino 소스와 보드 설계·조립 의뢰 자료**입니다. 실물 센서/음원/기판 시험은 아직 하지 않았습니다. Gerber 제조 파일이 아닌 회로 설계 입력 자료입니다. 제작자에게 `hardware`와 `docs` 폴더, `arduino` 폴더를 함께 보내세요.

## 1. 지금 가지고 있는 Uno로 시작하기

1. TCS3200 모듈과 **음원을 생성하는 VS1053 모듈**을 준비합니다. 일반 DIN MIDI Shield는 음원이 아니므로 혼자서는 악기 소리를 만들지 못합니다.
2. 이미 가진 보드가 **SparkFun Musical Instrument Shield DEV-10587**이면 Uno 위에 끼웁니다. D3=MIDI, D4=Reset이므로 센서는 아래 D5–D9를 씁니다. MP3 Player Shield나 다른 버전은 핀 충돌이 달라 이 배선을 그대로 쓰지 않습니다.
3. 새로 구매하거나 Nano로 줄일 때는 **Adafruit VS1053 Codec breakout PID 1381 v2/v4**를 기준으로 합니다. RX/RST 입력의 5V 호환과 GPIO1/0, 3V3, AGND가 노출된 제품입니다. 이름만 같은 무명 VS1053 모듈은 핀·레벨 변환·출력 결합 회로가 다를 수 있습니다.
4. Arduino IDE에서 `arduino/ColorPipette_v42/ColorPipette_v42.ino`를 엽니다. 같은 폴더의 `Mapping.h`, `Config.h`를 함께 유지합니다.
5. 보드 **Arduino Uno** 또는 **Arduino Nano / ATmega328P**를 선택합니다. Nano 구형 호환품은 업로드 시 `Old Bootloader` 선택이 필요할 수 있습니다. 보드 칩 자체는 classic ATmega328P여야 합니다.
6. 업로드 후 Serial Monitor를 **115200 baud / Newline**으로 엽니다. 외부 라이브러리 설치는 없습니다. SoftwareSerial과 EEPROM은 Arduino AVR Boards 코어에 포함됩니다.
7. 먼저 `T 0 100 50`을 보내 음원 배선부터 시험합니다. 이어 `T 60 0 50`으로 노이즈 성분을 확인합니다.
8. 실제 센서에 흰색 기준을 놓고 `W`, 검정 기준을 놓고 `B`를 각각 보냅니다. 둘 다 성공하면 EEPROM에 저장됩니다. 거리·조명을 고정하고 보정 중 대상물을 움직이지 않습니다. EEPROM은 보정 명령 때만 기록합니다.
9. `S`는 한 번 측정, `L`은 자동 반복 켜기/끄기입니다. 처음 전원을 켰을 때는 자동 재생하지 않습니다.

**음원 없이 Uno와 부저만으로는 이 v4.2의 12개 악기·혼합음을 재현할 수 없습니다.** 부저 버전은 이 패키지에 포함하지 않습니다.

## 2. 핀별 배선

| Uno / Nano의 실크 표기 | 연결 대상 | 비고 |
|---|---|---|
| 5V | TCS3200 VCC, Adafruit VS1053 VIN/VCC | USB 전원만 사용, VIN에 5V를 넣는 구조 아님 |
| GND | 두 모듈 GND, 버튼 공통 | 공통 기준 |
| D3 | VS1053 RX / MIDI IN | 31250 bps TTL UART. DIN MIDI 케이블과 다름 |
| D4 | VS1053 RST | 전원 투입 시 펌웨어가 reset |
| D5 | TCS3200 OUT | **Timer1 T1 입력**, 변경 불가 |
| D6 | TCS3200 S0 | HIGH |
| D7 | TCS3200 S1 | LOW → 출력 20% |
| D8 | TCS3200 S2 | 필터 선택 |
| D9 | TCS3200 S3 | 필터 선택 |
| GND | TCS3200 OE | 노출되어 있으면 접지. OE는 active-low |
| A0 | 측정 버튼 → GND | INPUT_PULLUP |
| A1 | 기준 버튼 → GND | INPUT_PULLUP |
| A2 | 음소거 버튼 → GND | INPUT_PULLUP |
| VS1053 **자체 3V3** | VS1053 GPIO1 | MIDI 부트. **5V 연결 금지** |
| GND | VS1053 GPIO0 | SPI 부트 비활성 |

TCS3200 보드별 헤더 순서가 다르므로 색깔 선이나 헤더 위치가 아닌 **인쇄된 핀 이름**으로 연결합니다. 센서 모듈 LED 전원 방식도 제품별로 다릅니다. 이 코드는 LED 제어핀을 쓰지 않으므로 모듈 설명에 따라 LED를 항상 켜고 동일한 조명 조건을 유지하세요. LED 핀을 확인 없이 MCU에 직접 연결하지 마세요.

**오디오:** Adafruit v2/v4의 LOUT/ROUT/AGND를 오디오 잭 또는 앰프 입력에 연결합니다. 4Ω/8Ω 스피커를 핀에 직접 연결하지 않습니다. SparkFun shield는 자체 3.5mm 잭을 사용합니다. 구형/무명 모듈의 GBUF는 GND가 아니므로 접지에 연결하면 안 됩니다. 소형 스피커가 필요하면 후속 보드에 별도 앰프를 추가하며 현재 회로 범위는 이어폰 또는 powered speaker 입력까지입니다.

## 3. 명령과 버튼

| 명령 | 기능 |
|---|---|
| `W` / `B` | 흰색 / 검정 주파수 보정; 각각 8회 평균 |
| `K` | 현재 보정값 출력 |
| `X` | 보정 삭제. 기준색과 맥락도 초기화 |
| `S` | 실제 센서 한 번 측정 |
| `L` | 실제 센서 반복 측정 켜기/끄기 |
| `T 358 100 50` | H(°), S(%), L(%)를 직접 입력하는 음원/알고리즘 시험 |
| `O0` | 자동 음역 선택 |
| `O1` / `O2` | 저음 / 고음 고정 |
| `O3` | 저장된 기준색을 기준으로 음역 선택 |
| `R` | 직전 측정 또는 T 입력을 기준으로 저장 |
| `P` | 저장된 기준음을 그대로 재생; 자동 반복 중지 |
| `C` | 기준색 삭제 |
| `M` | 음소거 켜기/끄기 |
| `U` | 직전 측정 맥락만 초기화 |
| `?` | 도움말과 CSV 헤더 |

A0 버튼 짧게: 한 번 측정 / 1.2초 이상: 반복 켜기·끄기. A1 짧게: 현재 결과를 기준으로 저장 / 1.2초 이상: 기준음 재생. A2: 음소거 토글. 버튼은 **누르고 뗄 때** 실행되고 30ms debounce를 적용합니다. 센서 측정 중 버튼/명령 처리는 약 130ms까지 늦을 수 있고 보정 중에는 약 1초 지연됩니다.

기준 비교 예: 기준색에 `S` → `R` → `O3`; 대상색에 `S`; `P`로 기준음 반복 재생. 기준색은 RAM에 보관하므로 전원을 끄면 지워집니다. 흑백 보정만 EEPROM에 남습니다.

## 4. 전원과 소형화

첫 시제품은 **USB → Uno/Nano → 센서·음원 모듈** 한 경로로 공급합니다. 별도 배터리/충전기 회로는 포함하지 않았습니다. 외부 5V와 USB를 동시에 병렬 연결하는 회로를 만들지 않습니다. 제작자는 모듈과 LED의 실제 전류를 측정해야 하며, 스피커 앰프를 추가한다면 전원 예산을 다시 설계합니다.

새 작은 보드의 성격은 **carrier board(모듈 연결 기판)**입니다. 이번 회로는 12핀 MCU 하네스, 8핀 센서 하네스, 8핀 음원 하네스, 버튼 3개, 전원 바이패스를 정의합니다. Nano와 VS1053을 기판에 직접 꽂는 소켓의 위치/부품 치수는 확정하지 않았습니다. 제작자가 실물을 측정한 뒤 이 하네스를 소켓 배치로 전환하거나 보드 밖 모듈을 케이블로 연결할 수 있습니다.

`hardware/Carrier_Interconnect.sch`의 **J1/J2/J3 번호는 새 보드 커넥터 번호**입니다. Nano 자체의 물리 핀 번호나 TCS3200/VS1053의 기존 헤더 순서를 의미하지 않습니다. 반드시 `connections.csv`에 따라 맞춤 하네스를 제작합니다.

## 5. 알고리즘과 하드웨어에서 근사되는 것

전체 수식은 `Algorithm_Specification.md`를 참고하세요. HSL/음역 선택 수치는 Colab과 동일합니다. Arduino는 센서 주파수 → 흑백 정규화 → 선택적 선형 센서 색행렬 → 근사 sRGB 인코딩 → HSL을 사용합니다. TCS3200의 RGB 필터는 sRGB의 정확한 원색 감도가 아니므로 흑백 보정만으로 표준 측색값이 되지 않습니다.

음원 두 채널에서 인접 악기를 같은 피치로 재생하고 CC11을 조절합니다. 음높이는 가장 가까운 MIDI 음과 ±2반음 Pitch Bend를 사용하여 반음 사이를 표현합니다. 노이즈는 9번 채널(표시상 채널 10)의 closed hi-hat(42)을 80ms 간격으로 재타격하는 근사입니다. Colab의 500ms 합성 노이즈와 파형/시간 구조가 다릅니다.

VS1053의 MIDI 볼륨 곡선을 일반적인 제곱형으로 가정해 역변환하지만, 이는 실측 보정이 아닙니다. 명도 매핑의 정확한 dBFS/SPL 또는 플랫폼 간 같은 loudness를 주장하면 안 됩니다. `Config.h`의 악기별 trim, master, 색행렬은 pilot 측정 후 수정합니다. 음량/피치를 검증하지 않은 채 실험 자극으로 고정하지 마세요.

Timer1은 센서 주파수 카운트 전용입니다. Servo 또는 Timer1 PWM(특히 D9/D10) 라이브러리를 추가하면 충돌합니다. D9는 여기서 단순 디지털 필터 제어핀입니다. USB Serial(D0/D1)은 로그용이며 MIDI는 D3 SoftwareSerial입니다.

## 6. 파일 구조와 제작자에게 보낼 자료

- `arduino/ColorPipette_v42/`: 업로드할 스케치·설정·공통 매핑
- `hardware/Carrier_Interconnect.sch`, `Carrier_Interconnect-cache.lib`: KiCad에서 열 수 있는 legacy 회로도와 기호. 현대 KiCad에서 열고 새 `.kicad_sch`로 저장 가능
- `hardware/Carrier_Wiring.svg`: 사람이 읽는 신호/전원 배선도
- `hardware/connections.csv`: 커넥터 핀·네트·실물 핀의 정확한 대응
- `hardware/BOM.csv`: 부품표. 제조사의 실제 재고·가격은 별도 확인
- `hardware/Fabrication_Request_KO.md`: 업체에 보낼 설계·조립 의뢰서
- `docs/Algorithm_Specification.md`: 매핑·파라미터·앵커 주파수
- `docs/Bench_Acceptance.md`: 전원·센서·음원·기준 비교의 실물 시험 순서
- `docs/Validation_Report.md`: 실행한 검증과 아직 수행하지 않은 검증
- `tools/serial_logger.py`: 시리얼 CSV 수집 도구
- `reference_code/`: Colab과 동일한 JS 매핑·합성 코드 및 검증 코드

## 7. 1차 근거

검토일: 2026-10-16. 문서/부품 버전 차이는 조립 전에 재확인합니다.

- W3C, HSL: https://www.w3.org/TR/css-color-4/#the-hsl-notation
- ams TCS3200, filter/scaling table & decoupling: https://look.ams-osram.com/m/664723bdb31f55db/original/TCS3200-DS000107.pdf
- VLSI VS1053b, MIDI controls, GM instruments, boot: https://www.vlsi.fi/fileadmin/datasheets/vs1053.pdf
- Adafruit VS1053 MIDI: https://learn.adafruit.com/adafruit-vs1053-mp3-aac-ogg-midi-wav-play-and-record-codec-tutorial/midi-connections
- Adafruit audio output: https://learn.adafruit.com/adafruit-vs1053-mp3-aac-ogg-midi-wav-play-and-record-codec-tutorial/audio-connections
- Adafruit module PID 1381: https://www.adafruit.com/product/1381
- SparkFun Musical Instrument Shield: https://github.com/sparkfun/Music_Instrument_Shield
- Arduino Nano pinout: https://docs.arduino.cc/resources/pinouts/A000005-full-pinout.pdf
