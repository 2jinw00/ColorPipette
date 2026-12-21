# Color Pipette v5.0 — Technical Implementation Specification

**Decision date:** 2026-10-26  
**Mode:** Named Color uneven anchors / Audio Only / external PC sound output  
**Status:** Implementable architectural baseline. Perceptual effectiveness and hardware operation not yet validated.

## 0. 목적과 범위

사용자가 비시각적 소리 정보로 색의 **범주(Named Color)**뿐 아니라 **연속적인 상대 위치**와 채도·명도 차이를 식별할 수 있는지 검증한다. 색 이름을 읽어주는 앱과의 기능적 차이는 범주 사이의 연속성, 비교, 변별 과제에서 평가한다.

- 입력: HSL 슬라이더(기준), USB 연결 RGBC 센서(제2단계)
- 출력: 컴퓨터 이어폰/헤드폰의 지속음. **햅틱 사용하지 않음.**
- 마이크로컨트롤러: ESP32-S3. MCU는 색상 센서 데이터를 전송하며 PC가 음향 계산을 수행한다.
- 테스트 축: 식별, 변화 방향, 범주 중간점 판별, H/S/L 차이 비교
- 초기 브라우저 음색은 악기를 실제로 녹음한 것이 아니라 합성 모사 음색임을 명시한다.

## 1. 색 좌표와 7개 비등간격 Named Color Anchors

| ID | Named color | HSL hue (deg) | 초기 패치 이름(합성 모사, 확정 음원 아님) | 전 기준점과 간격 |
|---|---|---:|---|---:|
| R | Red / 빨강 | 0 | trumpet | from Violet 75° |
| O | Orange / 주황 | 30 | kalimba | 30° |
| Y | Yellow / 노랑 | 60 | flute | 30° |
| G | Green / 초록 | 120 | cello | 60° |
| C | Cyan / 청록 | 180 | clarinet | 60° |
| B | Blue / 파랑 | 240 | marimba | 60° |
| V | Violet / 보라 | 285 | oboe | 45° |
| closure | Red / 빨강 | 360 ≡ 0 | trumpet | 75° |

**설계 결정:** 7개 기준점을 색 이름이 주는 앵커로 활용하며 균등 60°로 나누지 않는다. 청록을 추가한 이유는 초록(120°)–파랑(240°) 사이 120°의 빈 구간을 방지하기 위함이다. '남색'은 명칭/범주의 애매함 때문에 v5 기본값에서는 제외하되 데이터 기반 재선정은 가능하다. Violet=285°도 지각적 경계에 대한 정설이 아니라 실험용 파라미터다. 원래의 '빨주노초파보'만 남기면 G–B 구간이 너무 넓어지는 트레이드오프가 있다.

주의: HSL Hue의 각도는 화면 RGB 색 공간에 해당하는 수치이며 사람의 색 이름 범주 경계와 동일한 지각적 간격이 아니다. 현 시점에서 Color Naming 실험 데이터로 추정한 분할점이 아니며, **명시적 설계값**이다.

## 2. 수학적 mapping

### 2.1 Hue circular interpolation

주어진 Hue를 `H_mod = ((H % 360) + 360) % 360`으로 정규화한다. `a_i ≤ H < a_(i+1)`인 구간을 선택하고, 마지막 보라 285° → 빨강 360°에서는 다음 앵커를 360°로 간주한다. 비율:

`t = (H - a_i)/(a_(i+1)-a_i)`, 0≤t<1

두 음원 혼합:

`w_i = cos(pi*t/2)`

`w_next = sin(pi*t/2)`

이 두 gain은 전력 합이 1이지만 서로 유사한 소리는 상관관계 때문에 실제 loudness가 달라질 수 있다. 추후 각 샘플의 reference RMS/LUFS 보정과 동일 음높이/음량 샘플의 크로스페이드 실험이 필요하다.

### 2.2 Saturation (colored timbre vs noise)

`S∈[0,1]` : 

- colored timbre gain `G_hue = 0.58*S^0.9`
- filtered noise gain `G_noise = 0.29*(1-S)^0.85`

현재 노이즈는 고역 통과/저역 통과 필터를 적용한 연속 잡음이다. 교수 피드백의 '타악기성'은 설계 목표이며 합성 노이즈만으로 완성되지 않았다. 차후 브러시/드럼 샘플, pulse-density 질감 간 비교가 필요하다.

### 2.3 Lightness — Audio Only, continuous pitch

**정책:** L은 길이·간격·전체 음량이 아니라 **fundamental pitch**에 매핑한다. 악기 간 혼합은 같은 fundamental frequency를 공유한다.

`midi(L) = 60 + 16*L`

`f(L) = 261.625565 * 2^(16*L/12) Hz`, L∈[0,1]

- L=0 → C4 ≈ 261.6 Hz
- L=0.5 → G#4 ≈ 415.3 Hz
- L=1 → E5 ≈ 659.3 Hz

장점: 연속성, 변화 방향, 즉각적인 상대 크기 비교 가능. 단점: 절대 피치 기억 부담, 악기별 샘플과 피치에 따른 음색 변화, 밝기의 직관적 매핑 불확실성. 따라서 L은 '절대 밝기 명명'보다 '더 밝다/더 어둡다' 2AFC 비교를 먼저 평가한다.

### 2.4 무채색 필수 예외처리

S=0에서는 Hue가 정의되지 않는다. S=0에서도 f(L)로 연주되는 **중성 정현파 기준음(neutral pitch carrier)**을 남긴다:

`G_neutral = 0.22*(1-S)^1.1 + 0.018`

- Black: S=0, L=0 → 기준음 261.6Hz + 노이즈
- Gray: S=0, L=0.5 → 기준음 415.3Hz + 노이즈
- White: S=0, L=1 → 기준음 659.3Hz + 노이즈

이 설계는 무채색 중 Hue 정보가 남지 않도록 colored instrumental gain을 0으로 만들면서도 명도 정보를 제공한다. 그러나 neutral tone과 노이즈가 서로 마스킹될 수 있어 출력 레벨을 검증해야 한다.

### 2.5 출력 안정화

- 슬라이더 변화 시 각 gain/frequency는 약 `timeConstant = 35ms`로 평활화한다.
- 센서 측정 프레임은 최근 5개 각 채널의 중앙값으로 안정화한다.
- 실험 중 볼륨 조절이 무분별하면 L/채도 판단에 혼동이 발생하므로, 참가자 조건에서는 보정된 고정 레벨을 사용한다.
- Compressor는 clipping 보호용으로 사용하며 equal-perceived-loudness의 대체물이 아니다.

## 3. Software Architecture

- `mapping.mjs`: 좌표 wrap, anchor search, crossfade, L→pitch, S→gain, RGB↔HSL
- `audio.mjs`: AudioContext, seven synthesis placeholders, neutral carrier, filtered noise, real-time smoothing
- `serial.mjs`: user-triggered Web Serial, 115200 bps, `rgbsample` newline JSON 파싱
- `ui.mjs`: sliders/presets, Start/Stop, sensor 2점 보정, reference, CSV 로그
- `index.html`+`style.css`: 컨트롤/시각화/데모 화면
- `tests/mapping.test.mjs`: Hue 경계 및 원형 순환, 무채색, RGB/HSL, 센서 보정 테스트
- `firmware/`: RGBC raw 전송 Arduino firmware

**후속 교체를 위한 인터페이스:** 오디오 내부 구성만 교체하고 `update(H,S,L)`를 보존한다. 실제 SoundFont 또는 개별 악기 샘플은 `InstrumentVoice` 모듈로, 샘플 로딩/음높이 유지/발음 안정성/라우드니스 보정을 독립시킨다. 현재 코드에는 SoundFont가 포함되지 않는다.

### Device → Computer protocol

- Transport: USB CDC serial, 115200 baud, newline-delimited JSON
- Frame schema:

`{"type":"rgbsample","seq":42,"ms":123456,"r":321,"g":280,"b":220,"c":450,"pressed":false}`

- `r,g,b,c` are raw sensor ADC counts (not 0..255 RGB display values).
- PC maintains dark/white reference and derives coarse RGB; no false promise of colorimetric accuracy.
- Preferred future telemetry fields: integration time, sensor gain, calibration ID, clip/saturation flag, raw history and illumination state.

## 4. Planned hardware

### Chosen baseline

- Seeed Studio XIAO ESP32-S3
- Genuine Adafruit TCS34725 breakout (3.3V-compatible)
- USB-C data cable to host PC
- One optional push button
- 3D-printed two-part handheld pipette shell
- Computer headphones as sound output

No haptic driver, power amp, local speaker, MIDI interface, or custom PCB required in v5.

### Pin wiring

See `hardware/WIRING.md` for exact D4/GPIO5 SDA, D5/GPIO6 SCL, D3/GPIO4 optional button. Important: M5Stack Unit Color is a **different board** with officially specified 5V connector power; do not substitute without assessing I2C signal levels.

### Sensor calibration (provisional)

For each raw channel x∈{R,G,B}: `x_norm = clip((x_raw - x_black) / (x_white - x_black), 0, 1)`. Then transform normalized display RGB → HSL.

This is a **demo calibration**, not validated measurement of real object colors. Next iteration requires a stable geometry, known LED illuminant, color standards, a 3×3 matrix or perceptual color correction, and a reference dataset for repeatability and ΔE analysis.

## 5. Milestones / acceptance gates

| Gate | Done when | Artifact |
|---|---|---|
| M0 computational model | wrap 359→0, unequal anchors, S=0 cases covered by unit tests | mapping module/test |
| M1 sonic demo | sliders change without clicks; grayscale pitch is audible; no hard discontinuity near wrap | Web Simulator demo |
| M2 acoustic discrimination | two-anchor mixtures vs solo anchors differentiated above chance in small internal pilot; no claims before data | confusion matrix and notes |
| M3 hardware streaming | raw RGBC JSON streams ~5–15 Hz reliably for 5 continuous minutes | serial logs |
| M4 calibration quality | sensor 5 repeats per reference color; error logged with physical setup controls | calibration table |
| M5 handheld mockup | sensor/MCU/button/cable fit; single-hand use possible | 3D model / photos |
| M6 human-subject research | only after IRB approval and within approved conditions | approved protocol and study log |

Above targets are **developer acceptance criteria**, not measured results.

## 6. Schedule (based on planning date 2026-10-26)

- Oct 26–28: browser demo + anchor list + grayscale/mapping tests.
- Oct 29–30: audition synthetic placeholders, source real licensed samples, determine exact BOM and order.
- Oct 31–Nov 2: flash MCU; serial pipeline; rough calibration; assembly test.
- Nov 3–4: printed case/fit check; labeled comparison recordings and demonstration script.
- Nov 5–6: summarize results/known defects, IRB status and next evaluation plan for meeting.

## 7. Risks / design decisions

1. **Pitch–timbre interaction:** manipulating all oscillator frequencies changes perceived instrumental character. If it obscures Hue, hold instrument pitch fixed and move L into separate low-volume pitch carrier (retaining tone at S=0), or examine timbral-filter alternatives in the next research iteration.
2. **7-voice auditory classification:** distinguishability is empirical, not implied by instrument labels. Constrain to 4–5 classes if pilot shows severe confusion; document deviation from seven named-color anchors.
3. **Continuous vs category perception:** Named-color anchors are symbolic design choices, not validated perceptual boundaries. Evaluate comparisons before absolute color naming.
4. **Saturation & pitch masking:** strong noise at S=0 may mask lightness carrier. Normalize spectrum/loudness and pilot neutral-sound audibility.
5. **Hardware calibration:** raw RGBC scaling is not an absolute HSL instrument. Work on reproducibility before making chromatic accuracy claims.
6. **IRB:** audio-only implementation may differ from prior multimodal protocol. Verify permitted study procedures before participant recruitment.

## 8. References / technical sources

- https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/
- https://learn.adafruit.com/adafruit-color-sensors/assembly-and-wiring
- https://www.adafruit.com/product/1334
- https://developer.mozilla.org/en-US/docs/Web/API/Web_Serial_API
- https://docs.m5stack.com/en/unit/Unit_Color
