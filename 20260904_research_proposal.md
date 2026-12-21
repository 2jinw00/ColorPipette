# 시각적 색 비교 접근성을 위한 Color Pipette 연구
## — From **Color as Data** to **colour as Experience**

> 본 문서는 사혁신 3·5에서 기획한 **Color Pipette**를 사혁신 6에서 실제 작동 가능한 시스템으로 구현하기 위한 프로젝트 제안서이다.  
> 프로젝트의 핵심 목표는 색을 단순히 이름으로 알려주는 것이 아니라, **사용자가 기준색(reference color)과 대상색(sample color)의 차이를 직접 탐색하고 경험할 수 있는 비시각적 인터페이스**를 구현하는 것이다.

<br>

## I. 서론 : 색을 ‘아는 것’과 색을 ‘비교하는 것’의 차이

색은 의류 선택, 물체 구분, 미술·디자인 활동, 재료 탐색 등 다양한 일상 행위에서 중요한 정보를 제공한다. 그러나 색 정보를 시각적으로 안정적으로 활용하기 어려운 상황에서는 “이 물체가 무슨 색인가?”라는 질문뿐 아니라, **“이 색이 내가 기준으로 삼은 색과 얼마나 비슷하거나 다른가?”**라는 비교 행위 자체가 어려워진다.

기존의 비시각적 색 정보 제공 방식은 대체로 측정된 색을 특정한 색 이름으로 변환하는 데 집중한다. 예를 들어 센서가 감지한 값을 “Blue”, “Dark Red”, “Light Green”과 같은 언어적 범주로 전달하는 방식이다. 이러한 접근은 색을 식별(color identification)하는 데는 유용할 수 있으나, 사용자가 두 색 사이의 미세한 차이를 연속적으로 탐색하거나 자신만의 기준색과 비교하는 데에는 한계가 있다.

이 프로젝트가 다루는 핵심 문제는 **색 정보의 부재 자체보다 색 비교 과정의 접근성 부족**이다.  
즉, 사용자가 알고 싶은 것은 반드시 색의 객관적 이름만이 아니라 다음과 같은 관계적 정보일 수 있다.

- 두 색이 거의 같은가, 상당히 다른가?
- 기준색보다 더 밝거나 어두운가?
- 비슷한 계열 안에서 색조가 어느 방향으로 변화하는가?
- 여러 물체를 연속적으로 탐색했을 때 어느 것이 기준색에 가장 가까운가?

따라서 Color Pipette는 기존의 **Color → Language** 방식에서 벗어나, 측정된 색 차이를 소리로 변환하여 사용자가 색 사이의 관계를 직접 탐색하도록 하는 **Color → Sound → colour** 인터페이스를 제안한다.

<br>

## II. 문제 정의 : Color Identification에서 Color Comparison으로

### 2.1. 문제 의식

본 프로젝트는 색 정보 접근을 “색 이름을 제공하는 문제”로만 정의하지 않는다.

색은 연속적인 물리·지각적 공간을 가지지만, 색 이름은 이를 제한된 언어적 범주로 압축한다. 따라서 “Blue”라는 동일한 이름으로 표현되는 두 색도 실제로는 밝기, 채도, 색조 등에서 상당한 차이를 가질 수 있다.

특히 사용자가 특정한 색을 기준으로 다른 물체를 비교하고자 할 때, 단순한 색 이름은 다음과 같은 질문에 충분히 답하지 못한다.

> “이 색은 파란색인가?”가 아니라  
> **“이 색은 내가 찾는 파란색과 얼마나 가까운가?”**

### 2.2. 구체적 문제점

기존의 색 인식 보조 방식에는 다음과 같은 한계가 있다.

1. **범주화 중심**
   - 연속적인 색 공간을 제한된 색 이름으로 변환한다.
   - 미세한 색 차이가 동일한 이름 아래 사라질 수 있다.

2. **절대값 중심**
   - 시스템이 정한 색 이름을 알려주지만, 사용자가 선택한 기준색과의 관계는 직접적으로 제공하지 않는다.

3. **탐색성 부족**
   - 여러 지점을 연속적으로 찍으며 “어느 쪽이 더 비슷한가”를 감각적으로 비교하기 어렵다.

4. **언어적 중재**
   - 사용자는 센서가 제공한 이름을 다시 머릿속에서 해석하여 색 관계를 추론해야 한다.

### 2.3. Pain Point

> **사용자가 특정 기준색과 주변의 여러 색을 비교하고자 할 때, 기존 방식은 각 색에 이름을 붙여줄 수는 있지만 두 색 사이의 연속적인 차이를 직접적으로 탐색하게 해주지 못한다.**

따라서 사용자는 색 차이를 스스로 감각적으로 비교하기보다, 색 이름이나 제3자의 설명과 같은 외부의 언어적 범주에 의존하게 된다.

본 프로젝트는 바로 이 **“independent color comparison”의 부재**를 핵심 pain point로 설정한다.

<br>

## III. 접근 방식 : Color를 측정하고, colour를 경험하게 하기

본 프로젝트에서는 의도적으로 **Color**와 **colour**를 서로 다른 개념으로 정의한다.

| 개념 | 정의 | 시스템에서의 역할 |
|---|---|---|
| **Color** | 측정·계산 가능한 색 | Sensor, RGB/XYZ/CIELAB, Hue, Lightness, Chroma, ΔE |
| **colour** | 사용자가 감각하고 경험하는 색 | Similarity, Difference, Exploration, Perception |

즉,

> **Color = color as data**  
> **colour = color as experience**

Color Pipette는 이 둘 사이를 연결하는 변환 장치이다.

### 3.1. 핵심 변환 구조

**Physical Surface**  
↓  
**Color Measurement**  
↓  
**Reference–Sample Comparison**  
↓  
**Sonification**  
↓  
**colour Experience**

이를 한 문장으로 표현하면 다음과 같다.

> **Color Pipette transforms Color as data into colour as experience.**

### 3.2. Reference-based Interaction

Color Pipette는 절대적인 색 이름보다 **reference–sample relationship**을 중심으로 작동한다.

사용자는 먼저 하나의 색을 기준색으로 설정한다. 이후 다른 표면을 반복적으로 측정하면 시스템은 각 표본색을 기준색과 비교하여 그 차이를 소리로 전달한다.

따라서 사용자는 다음과 같은 탐색을 수행할 수 있다.

- 여러 옷 중 기준색과 가장 가까운 색 찾기
- 한 재료 표면에서 색이 변화하는 지점 탐색하기
- 두 물체의 색 차이가 큰지 작은지 판단하기
- 비슷한 색 계열 안에서 미세한 차이를 비교하기

### 3.3. Continuous Sonification

본 프로젝트는 색 차이를 단순한 binary feedback으로 제공하지 않는다.

- Same / Different
- Correct / Wrong

와 같은 구분보다, **차이의 정도와 방향을 연속적인 auditory parameter로 표현**하는 것을 목표로 한다.

후보 mapping은 다음과 같다.

| Color Parameter | Auditory Parameter 후보 |
|---|---|
| Overall Difference (ΔE) | 음의 긴장도, roughness, modulation depth |
| Hue Difference | Pitch 또는 timbre 변화 |
| Lightness Difference | 음높이 범위 또는 brightness/clarity |
| Chroma/Saturation Difference | sharpness, harmonic density, noise component |

최종 mapping은 임의로 고정하지 않고, 구현과 비교 테스트를 통해 **구별 가능성(discriminability), 학습 가능성(learnability), 일관성(consistency)**을 기준으로 선정한다.

<br>

## IV. 기획 : Color Pipette 시스템 설계

### 4.1. 전체 시스템 구조

Color Pipette의 전체 파이프라인은 다음과 같다.

**① Reference Selection**  
↓  
**② Reference Measurement / Storage**  
↓  
**③ Point Sampling**  
↓  
**④ Sample Color Measurement**  
↓  
**⑤ Color-space Conversion**  
↓  
**⑥ Reference–Sample Difference Calculation**  
↓  
**⑦ Sound Mapping**  
↓  
**⑧ Auditory Feedback**

시스템은 크게 네 개의 subsystem으로 나뉜다.

1. **Color Sensing**
2. **Color Comparison**
3. **Sonification**
4. **Physical Interaction**

### 4.2. Color Sensing Module

#### 목적
특정 표면의 색을 주변 조명의 영향을 가능한 한 줄인 상태에서 반복적으로 측정한다.

#### 주요 구성
- RGB 또는 spectral/color sensor
- controlled white LED
- 일정한 sensor–surface distance를 유지하는 tip 구조
- microcontroller

#### 주요 요구사항
- 동일 표면 반복 측정 시 값의 변동이 작아야 한다.
- 주변 조명 변화의 영향을 최소화해야 한다.
- 사용자가 표면에 접촉했을 때 측정 위치가 명확해야 한다.
- 한 손으로 반복 측정할 수 있을 정도로 응답 속도가 빨라야 한다.

### 4.3. Color Comparison Module

#### 입력
- Reference Color
- Sample Color

#### 처리
1. 센서의 raw color data 획득
2. calibration 적용
3. 비교 가능한 color space로 변환
4. reference–sample difference 계산

초기 구현에서는 RGB 기반의 단순 차이와 perceptual color space 기반 비교를 함께 검토하고, 최종적으로는 **CIELAB 기반 ΔE**와 개별 색 요소의 차이를 사용하는 방향을 우선 검토한다.

#### 출력
- Overall color difference
- Hue-related difference
- Lightness difference
- Chroma/Saturation-related difference

### 4.4. Sonification Module

Sonification module은 계산된 색 차이를 사용자가 들을 수 있는 소리 parameter로 변환한다.

핵심 원칙은 다음과 같다.

1. **Reference가 명확해야 한다.**
   - 기준색과 동일하거나 매우 가까운 상태의 sound state가 있어야 한다.

2. **차이가 커질수록 perceptual change가 증가해야 한다.**
   - 색 차이와 소리 차이의 방향성이 일관적이어야 한다.

3. **서로 다른 차원의 색 변화가 가능한 한 혼동되지 않아야 한다.**
   - 밝기 차이와 색조 차이가 동일한 소리 변화로만 표현되지 않도록 한다.

4. **짧은 학습으로 반복 비교가 가능해야 한다.**
   - 복잡한 음악적 규칙을 외우는 인터페이스가 되어서는 안 된다.

### 4.5. Physical Interaction Module

기기의 형태는 기존 사혁신 3·5에서 제안한 **pipette-like handheld device**의 affordance를 유지한다.

피펫은 사용자가 특정한 지점을 선택하여 “채취한다”는 행위를 자연스럽게 유도한다. Color Pipette는 이러한 물리적 interaction을 색 측정에 적용한다.

#### 주요 구성

| Component | Function |
|---|---|
| **10-step Dial** | 기준색 preset 또는 mode 선택 |
| **Reference Button** | 기준색 저장 / 기준 상태 확인 |
| **Pipette Tip** | 특정 지점 접촉 및 sampling |
| **Controlled LED** | 일정한 측정 환경 형성 |
| **Color Sensor** | 표면색 측정 |
| **Microcontroller** | 색 계산 및 시스템 제어 |
| **Sound Engine** | sonification 생성 |
| **Speaker / Earphone** | auditory feedback 출력 |

### 4.6. 핵심 UX Flow

**Select → Reference → Touch → Measure → Compare → Listen → Explore**

사용자는 화면을 보거나 복잡한 메뉴를 조작하지 않고도 이 흐름을 반복할 수 있어야 한다.

<br>

## V. 설계 원칙

### 5.1. Comparison before Naming

Color Pipette의 목표는 모든 색을 정확한 언어적 이름으로 번역하는 것이 아니다.

> **“What color is this?”보다  
> “How different is this from my reference?”를 우선한다.**

### 5.2. Point-based Exploration

넓은 장면 전체를 카메라로 해석하는 것이 아니라, 사용자가 직접 선택한 작은 지점을 측정한다.

이는 사용자가 측정 대상과 위치를 스스로 통제할 수 있게 한다.

### 5.3. Controlled Measurement

색 센서는 주변광과 측정 거리의 영향을 받기 때문에, tip과 자체 LED를 이용해 가능한 한 동일한 조건에서 측정한다.

### 5.4. Learnable Mapping

색과 소리의 연결은 “과학적으로 유일한 정답”을 찾는 문제가 아니라, 사용자가 짧은 시간 안에 관계를 학습하고 일관되게 사용할 수 있는 mapping을 찾는 문제로 정의한다.

### 5.5. Handheld Independence

최종 prototype의 핵심 interaction은 별도의 PC 화면 없이 기기 자체에서 수행될 수 있어야 한다.

<br>

## VI. 구현 범위 : 사혁신 6에서 완성해야 할 기능

사혁신 3·5에서 프로젝트의 개념, 형태, interaction, visual prototype을 설계했다면, 사혁신 6에서는 이를 **functional prototype**으로 전환한다.

### 6.1. Minimum Viable Prototype (MVP)

학기 중 반드시 구현할 기능은 다음과 같다.

1. **Reference Color 저장**
2. **Sample Color 반복 측정**
3. **Color-space 기반 색 차이 계산**
4. **색 차이에 따른 실시간 sound feedback**
5. **버튼/다이얼/tip을 이용한 physical interaction**
6. **Sensor → Algorithm → Sound → Interface 통합**

### 6.2. 구현 우선순위

**Measurement**  
→ **Comparison**  
→ **Sonification**  
→ **Physical Interaction**  
→ **Integration**  
→ **Validation**

각 단계는 다음 단계의 dependency가 되므로, 센서 안정성과 색 차이 계산을 먼저 확보한 뒤 소리 mapping과 physical integration을 진행한다.

<br>

## VII. 검증 계획

본 프로젝트의 검증은 **Technical Validation**, **Interaction Validation**, **Perceptual Validation**의 세 수준으로 나눈다.

### 7.1. Technical Validation

#### 1. Measurement Repeatability
> 동일한 표면을 반복 측정했을 때 얼마나 일관된 값을 얻는가?

- 동일 sample 반복 측정
- 평균 및 표준편차 기록
- 측정 위치·압력·거리 변화에 따른 오차 확인

#### 2. Environmental Robustness
> 주변광 조건이 달라져도 controlled illumination이 충분히 안정적인가?

- 실내 조명 조건 변화
- LED on/off 비교
- 주변광 변화에 따른 ΔE 또는 sensor-value drift 기록

#### 3. Reference–Sample Calculation
> 알려진 색 차이의 순서를 시스템이 안정적으로 보존하는가?

- 유사색 → 중간 차이 → 큰 차이로 구성된 test set 제작
- 계산된 difference ordering 비교

### 7.2. Interaction Validation

#### 1. Task Completion Time
> 기준색 설정부터 sample 비교까지 얼마나 빠르게 수행할 수 있는가?

#### 2. Operation Error
> 사용자가 reference 저장, sampling, 재측정을 혼동하지 않는가?

#### 3. Interaction Flow
> 별도 화면 없이 `Reference → Sample → Feedback`을 반복할 수 있는가?

### 7.3. Perceptual Validation

#### 1. Similarity Judgment Accuracy
> 사용자가 소리를 통해 둘 중 어느 sample이 reference에 더 가까운지 판단할 수 있는가?

#### 2. Difference Ordering
> 작은 차이 / 중간 차이 / 큰 차이를 순서대로 구분할 수 있는가?

#### 3. Mapping Learnability
> 짧은 학습 후 새로운 color pair에서도 mapping을 활용할 수 있는가?

<br>

## VIII. Project KPI

> 본 프로젝트의 KPI는 단순히 센서의 색 측정 정확도만이 아니라, **측정된 Color가 실제로 사용자의 colour comparison 경험으로 연결되는가**에 초점을 둔다.

### 1. Color Measurement Repeatability
- 동일 sample 반복 측정 시 편차 기록
- calibration 전/후 성능 비교
- 목표: 반복 측정 결과가 user interaction을 방해하지 않을 정도로 안정적일 것

### 2. Reference Similarity Discrimination
- 두 sample 중 reference와 더 가까운 색을 선택
- 정확도(%) 측정
- 목표: chance level을 충분히 상회하는 일관된 구별 성능 확보

### 3. Difference Ordering Accuracy
- 서로 다른 세 수준 이상의 color difference를 제시
- 사용자가 차이가 작은 순서대로 배열
- 순위 일치도 또는 정답률 측정

### 4. Interaction Latency
- sample 접촉 → 측정 → sound feedback까지의 시간
- 목표: 사용자가 연속적으로 여러 지점을 탐색할 수 있을 정도의 즉각성 확보

### 5. Mapping Learnability
- 짧은 training 전/후 accuracy 비교
- 학습 후 새로운 sample에 대한 generalization 확인

<br>

## IX. Final Outcome

### Functional Prototype
- Reference color 저장 기능
- Point-based color sensing
- Controlled illumination
- Color difference calculation
- Real-time sonification
- Dial / button / pipette-tip interaction
- Handheld integrated prototype

### Software / Technical Deliverables
- Sensor acquisition module
- Calibration procedure
- Color conversion & comparison module
- Sonification mapping module
- Prototype control code

### Evaluation Deliverables
- Measurement repeatability test
- Mapping comparison 결과
- 간단한 사용자 task 결과
- 최종 prototype demo 영상
- 프로젝트 기술 문서 및 개선점 정리

<br>

## X. 프로젝트의 핵심 명제

> **Color Pipette is not a device that tells users what a color is.**  
> **It is an interface that enables users to explore how colors differ.**

그리고 이를 프로젝트 내부의 개념어로 정리하면 다음과 같다.

> **Color as Data → Color Pipette → colour as Experience**
