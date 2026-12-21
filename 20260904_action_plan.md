# Project Plan : Color Pipette

> ## **Project Goal & Key Values**
> 기준색(reference color)과 대상색(sample color)의 차이를 측정하고 이를 실시간 소리로 변환하여, 사용자가 **색 이름에 의존하지 않고 색의 유사성과 차이를 탐색할 수 있는 functional Color Pipette prototype**을 구현하는 것

> **Core Concept**  
> **Color = measurable data**  
> **colour = perceptual experience**  
> **Color Pipette = Color → Sound → colour**

---

## Sequential Thinking Framework

| 단계 | 설명 |
|------|------|
| **1. 🔵 Observe** | 기존 기획, 사용자 문제, 기술적 요구사항을 다시 정의 |
| **2. 🟢 Orient** | 센서·색공간·sonification·interaction 대안을 비교 |
| **3. 🟡 Decide** | 구현 구조와 mapping을 확정하고 integration 순서를 결정 |
| **4. 🔴 Act** | subsystem 구현 → 통합 → 테스트 → 피드백 반영 |

---

## Development Dependency

**Problem Definition**  
↓  
**Color Measurement**  
↓  
**Calibration**  
↓  
**Reference–Sample Comparison**  
↓  
**Sonification**  
↓  
**Physical Interaction**  
↓  
**System Integration**  
↓  
**Validation**

> 각 단계는 다음 단계의 전제조건이다.  
> 특히 **측정값이 안정되기 전에 sound mapping을 정교화하지 않고**, **comparison pipeline이 동작하기 전에 physical housing을 고정하지 않는 것**을 원칙으로 한다.

---

# Weekly Plan

## W01 (08. 31. – 09. 06.) — `🔵 Observe`
> **Weekly Goal : 기존 기획 재정의 및 시스템 요구사항 확정**

### 해야 할 일
- 사혁신 3·5에서 수행한 Color Pipette 기획 정리
  - 사용자 문제
  - 기존 interaction
  - 제품 form factor
  - 기존 color-to-sound 아이디어
- 프로젝트의 pain point를 **Color Identification이 아닌 Color Comparison**으로 재정의
- **Color / colour** 개념 구분 확정
  - Color = measured / computed
  - colour = experienced / perceived
- 전체 UX flow 정리
  - `Reference → Sample → Compare → Listen → Explore`
- 시스템을 4개 subsystem으로 분해
  - Color Sensing
  - Color Comparison
  - Sonification
  - Physical Interaction

### Output
- Project Proposal v1
- System Architecture Diagram v1
- MVP Requirement List

---

## W02 (09. 07. – 09. 13.) — `🟢 Orient`
> **Weekly Goal : Color sensing 및 illumination 구조 후보 비교**

### 해야 할 일
- 사용 가능한 color sensor 후보 조사 및 비교
  - 측정 channel
  - sampling speed
  - interface
  - 크기
  - 가격
  - calibration 가능성
- 주변광 영향을 줄이기 위한 controlled LED 구조 검토
- sensor–surface distance를 고정하기 위한 pipette tip 구조 검토
- 초기 breadboard 수준에서 sensor reading이 가능한지 확인

### 비교 기준

| 항목 | 질문 |
|---|---|
| Repeatability | 같은 색을 반복 측정했을 때 값이 안정적인가? |
| Speed | 연속 탐색에 충분히 빠른가? |
| Size | handheld form factor에 들어갈 수 있는가? |
| Illumination | 자체 LED와 결합하기 쉬운가? |
| Calibration | reference color patch를 이용한 보정이 가능한가? |
| Integration | microcontroller와 안정적으로 통신 가능한가? |

### Output
- Sensor 후보 비교표
- Illumination / Tip 구조 후보
- Sensor acquisition test

---

## W03 (09. 14. – 09. 20.) — `🟡 Decide`
> **Weekly Goal : Measurement architecture 확정**

### 해야 할 일
- 최종 sensor 선정
- controlled illumination 방식 선정
- sampling distance / tip geometry의 기본 규격 결정
- microcontroller 및 software architecture 확정
- color data 처리 단계 결정
  - Raw Sensor Data
  - Calibration
  - Color-space Conversion
  - Reference–Sample Difference
- prototype wiring diagram 작성

### 핵심 결정
> **“무엇을 측정할 것인가?”와 “어떤 값까지 기기 내부에서 계산할 것인가?”를 확정**

### Output
- Hardware Architecture v1
- Wiring Diagram
- Color Data Pipeline Specification

---

## W04 (09. 21. – 09. 27.) — `🔴 Act`
> **Weekly Goal : Color Sensing Prototype #1 구현**

### 해야 할 일
- sensor + microcontroller 연결
- controlled LED 연결
- raw color data acquisition code 구현
- reference 저장 / sample 측정 기본 명령 구현
- 동일 표면 반복 측정 테스트
- serial monitor 또는 PC에서 측정값 logging

### 테스트
- 동일 sample 10–20회 반복 측정
- 센서 거리 변화
- LED on/off
- 주변광 변화

### Output
- **Color Sensing Prototype #1**
- Raw measurement dataset
- 반복 측정 결과 정리

---

## W05 (09. 28. – 10. 04.) — `🔴 Act`
> **Weekly Goal : Calibration 및 측정 안정성 확보**

### 해야 할 일
- 센서 반복 오차 분석
- 주변광 영향 분석
- sensor–surface distance 영향 분석
- calibration procedure 설계
- reference color patch를 이용한 보정
- 측정 실패 조건 정의
  - 표면과 너무 멀리 떨어짐
  - 반사율이 매우 높음
  - 주변광 영향이 지나치게 큼

### 판단 기준
> **Sound mapping을 시작하기 전에 “동일한 색을 다시 찍었을 때 유사한 값이 나오는가?”를 먼저 해결**

### Output
- Calibration Procedure v1
- 안정적 sampling condition
- Measurement Repeatability Report

---

## W06 (10. 05. – 10. 11.) — `🔴 Act`
> **Weekly Goal : Reference–Sample Color Comparison Pipeline 구현**

### 해야 할 일
- Reference Color 저장 기능 구현
- Sample Color 측정 및 비교 기능 구현
- sensor data의 color-space conversion 구현
- RGB 기반 차이와 perceptual color-space 기반 차이 비교
- CIELAB / ΔE 기반 comparison 우선 구현
- Hue / Lightness / Chroma 관련 개별 difference 추출

### Pipeline
`Sensor → Calibration → Color Space → Reference/Sample → Difference`

### Output
- Color Comparison Module v1
- Reference / Sample logging
- ΔE 및 component difference 계산 데모

---

## W07 (10. 12. – 10. 18.) — `🟢 Orient → 🟡 Decide`
> **Weekly Goal : Sonification mapping 후보 설계 및 비교**

### 해야 할 일
- “색의 어떤 차이를 소리의 어떤 차원에 대응시킬 것인가?”를 결정
- mapping 후보 2–3개 설계
- 각 mapping의 장단점 비교

### Mapping 후보 예시

| Color Difference | Sound Mapping 후보 |
|---|---|
| Overall ΔE | roughness / modulation / tension |
| Hue Difference | pitch / timbre |
| Lightness Difference | auditory brightness / register |
| Chroma Difference | harmonic density / noise |

### 평가 기준
- Discriminability
- Learnability
- Consistency
- Listening fatigue
- Reference state의 명확성

### Output
- Sonification Mapping Candidates
- Mapping Specification v1
- 간단한 비교용 sound samples

---

## W08 (10. 19. – 10. 25.) — `🔴 Act`
> **Weekly Goal : Sonification Prototype 구현**
>
> **비고 : 중간고사 및 수업 일정에 따라 hardware 작업보다 software 중심으로 진행 가능**

### 해야 할 일
- color difference → sound parameter 변환 코드 구현
- real-time sound generation 또는 playback 구조 구축
- reference와 유사한 상태 / 중간 차이 / 큰 차이의 sound 확인
- 여러 mapping 후보를 동일 color dataset으로 비교
- 필요 시 mapping 범위 normalization

### 테스트
- ΔE 증가에 따라 auditory difference가 일관되게 증가하는가?
- hue / lightness / chroma 차이가 지나치게 혼동되지 않는가?
- 소리가 너무 복잡하거나 피로하지 않은가?

### Output
- **Sonification Prototype #1**
- Color Dataset → Sound Demo
- Mapping 후보 축소

---

## W09 (10. 26. – 11. 01.) — `🔴 Act`
> **Weekly Goal : Physical Interaction 구현**

### 해야 할 일
- Reference button 연결
- 10-step dial 또는 rotary input 연결
- pipette tip의 contact / sampling interaction 구현
- speaker 또는 earphone output 연결
- `Reference → Sample → Sound`를 physical control만으로 수행
- breadboard prototype에서 handheld interaction prototype으로 전환 시작

### Interaction Flow
1. 기준색 지정
2. Reference 저장
3. 다른 표면에 tip 접촉
4. Sample 측정
5. 색 차이 계산
6. Sound feedback
7. 반복 탐색

### Output
- Physical Interaction Prototype
- Button / Dial / Tip input module
- Interaction demo video #1

---

## W10 (11. 02. – 11. 08.) — `🔴 Act`
> **Weekly Goal : 전체 시스템 통합**

### 해야 할 일
- Color Sensing + Calibration 통합
- Reference–Sample Comparison 통합
- Sonification 통합
- Button / Dial / Tip 통합
- latency 측정
- 연속 sampling 안정성 확인
- prototype housing 또는 임시 enclosure 제작

### 통합 목표
> PC의 serial monitor 없이도 최소한의 핵심 interaction이 동작하도록 만들 것

### Output
- **Integrated Functional Prototype v1**
- End-to-end demo
- Integration issue list

---

## W11 (11. 09. – 11. 15.) — `🔴 Act`
> **Weekly Goal : Technical + Perceptual Validation**

### Technical Test
- 동일 sample 반복 측정
- 주변광 변화
- sample 간 ΔE ordering
- interaction latency

### Perceptual / UX Test
- 두 sample 중 reference와 더 가까운 색 선택
- 작은 / 중간 / 큰 차이 ordering
- 짧은 training 전·후 성능 비교
- reference 저장 및 재측정 과정의 operation error 확인

### 우선 실험 과제
1. **Reference Matching**
   - A/B 중 기준색에 가까운 sample 선택
2. **Difference Ordering**
   - 3개의 sample을 기준색과 가까운 순서대로 배열
3. **Free Exploration**
   - 여러 표면 중 기준색과 가장 가까운 영역 탐색

### Output
- Validation Dataset
- Technical Test Report
- Preliminary User Test Result

---

## W12 (11. 16. – 11. 22.) — `🔴 Act → 🔵 Feedback`
> **Weekly Goal : Fine Tuning 및 최종 Demo 완성**

### 해야 할 일
- W11 결과를 바탕으로 calibration 보정
- sound mapping fine tuning
- latency 및 interaction 오류 수정
- housing / tip / control 배치 정리
- 최종 데모 scenario 구성
- 최종 영상 및 발표자료 제작
- 다음 iteration에서 필요한 개선점 정리

### Final Demo Scenario
1. 기준색 측정
2. Reference 설정
3. 여러 sample 측정
4. 실시간 sound difference 청취
5. 기준색과 가장 가까운 sample 선택
6. 결과 확인

### Output
- **Color Pipette Functional Prototype vFinal**
- Final Demo Video
- Final Test Report
- Project Documentation
- Next-step Improvement List

---

# Milestone Summary

| Phase | Week | 핵심 질문 | Milestone |
|---|---|---|---|
| **Define** | W01 | 무엇을 해결하는가? | Problem / UX / MVP 확정 |
| **Sense** | W02–W05 | 색을 안정적으로 측정할 수 있는가? | Calibrated Color Sensing |
| **Compare** | W06 | 기준색과 sample의 차이를 계산할 수 있는가? | Color Comparison Module |
| **Sonify** | W07–W08 | 색 차이를 구별 가능한 소리로 만들 수 있는가? | Sonification Prototype |
| **Interact** | W09 | 기기를 손으로 자연스럽게 사용할 수 있는가? | Physical Interaction |
| **Integrate** | W10 | 전체 pipeline이 하나로 작동하는가? | Functional Prototype |
| **Validate** | W11–W12 | 실제로 colour comparison을 가능하게 하는가? | Test + Final Demo |

---

# Final Outcome (by W12)

- Color sensor + controlled illumination module
- Reference / Sample measurement module
- Calibration pipeline
- CIELAB / ΔE 기반 color comparison
- Real-time sonification module
- Reference Button / Dial / Pipette Tip interaction
- Handheld integrated prototype
- Technical validation dataset
- Preliminary perceptual / UX test
- Final demo video
- Final project documentation

---

# Project KPI

> 시스템의 최종 성능은 **Color를 얼마나 정확히 측정했는가**와 함께, 그 정보가 **사용자의 colour comparison으로 얼마나 잘 전환되었는가**를 함께 평가한다.

## 1. Color Measurement Repeatability
> **Def : 동일한 표면을 반복 측정했을 때 sensor output이 얼마나 안정적인지 평가**

- **측정 방식**
  - 동일 sample 반복 측정
  - 평균 / 표준편차 / 변동계수 기록
- **비교**
  - Calibration 전 vs 후
  - LED on vs uncontrolled illumination

---

## 2. Reference Similarity Discrimination
> **Def : 사용자가 sonification을 듣고 두 sample 중 어느 것이 reference에 더 가까운지 판단할 수 있는지 평가**

- **측정 방식**
  - Reference 1개 + Sample A/B 제시
  - 두 sample의 실제 color difference 계산
  - 사용자의 선택 기록
- **정량화 지표**
  - Accuracy (%)
  - Difference size별 accuracy

---

## 3. Difference Ordering Accuracy
> **Def : 사용자가 여러 sample을 reference와 가까운 순서대로 배열할 수 있는지 평가**

- **측정 방식**
  - 3개 이상의 sample 제공
  - sonification만 이용해 순서 결정
- **정량화 지표**
  - 정답률
  - Rank correlation

---

## 4. Interaction Latency
> **Def : sample 접촉 후 auditory feedback이 제공되기까지의 시간을 평가**

- **측정 방식**
  - Tip contact / sampling trigger → sound onset 시간 측정
- **정량화 지표**
  - 평균 latency (ms)
  - 반복 측정 시 variation

---

## 5. Mapping Learnability
> **Def : 짧은 training 이후 사용자가 새로운 color pair에도 mapping을 적용할 수 있는지 평가**

- **측정 방식**
  - Training 전 baseline
  - 짧은 mapping 학습
  - 새로운 sample set으로 post-test
- **정량화 지표**
  - Pre / Post accuracy
  - 학습 후 novel sample performance

---

# 핵심 개발 원칙

> **Measure first, map second, integrate third.**

색 측정이 불안정하면 sound mapping의 의미가 없으며,  
sound mapping이 검증되지 않으면 physical form을 정교하게 만드는 것 역시 우선순위가 아니다.

따라서 12주 개발은 다음 순서를 유지한다.

> **Reliable Color → Meaningful Difference → Learnable Sound → Usable Pipette**
