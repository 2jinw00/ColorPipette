# Project Action Plan : Color Pipette
## W01–W12 Development Schedule

> **Project Goal**  
> 기준색(reference color)과 대상색(sample color)의 차이를 측정하고, 이를 실시간 소리로 변환하여 사용자가 여러 색을 비교·탐색할 수 있는 **functional handheld prototype**을 구현한다.

---

# Overall Development Flow

**1. 문제와 요구사항 확정**  
→ **2. 센서 및 광학 구조 선정**  
→ **3. 측정 안정화 및 calibration**  
→ **4. 기준색–대상색 비교 알고리즘 구현**  
→ **5. sonification mapping 설계**  
→ **6. 물리 인터페이스 구현**  
→ **7. 전체 시스템 통합**  
→ **8. 성능 및 사용성 검증**  
→ **9. 최종 prototype 정리**

---

# W01
## 08. 31. – 09. 06.
### 주간 목표
**프로젝트 범위와 구현 요구사항을 완전히 고정한다.**

### 세부 작업
1. 기존 사혁신 3·5 결과물 정리
   - 기존 제품 형태
   - 기존 interaction flow
   - reference color 설정 방식
   - sampling 방식
   - sound feedback 아이디어
   - 기존 렌더링 및 mock-up 정리

2. 이번 학기 구현 범위 정의
   - 반드시 구현할 기능(MVP)과 선택 기능 분리
   - “이번 학기에는 하지 않을 기능”도 명확히 정의
   - 스마트폰 앱 없이 standalone으로 구현할지 여부 결정
   - speaker / earphone 중 기본 출력 방식 결정

3. 사용자 interaction flow 확정
   - reference 설정
   - sample 측정
   - 비교 계산
   - sound 출력
   - 재측정
   - reference 변경
   - error 상황 처리

4. 시스템을 subsystem으로 분해
   - sensing
   - illumination
   - calibration
   - comparison algorithm
   - sonification
   - physical controls
   - enclosure / housing

5. 전체 개발 dependency 작성
   - 어떤 기능이 먼저 완성되어야 하는지 순서화
   - 병렬 개발 가능한 부분과 선행조건이 필요한 부분 구분

### 완료 기준
- 핵심 기능이 1페이지 안에 명확히 정의되어 있어야 함
- 시스템 전체 pipeline을 한 장의 diagram으로 설명할 수 있어야 함
- 각 subsystem의 입력/출력이 정의되어 있어야 함
- W02부터 하드웨어 선정 작업을 바로 시작할 수 있어야 함

### 산출물
- Requirement Specification v1
- MVP / Optional Feature List
- System Architecture Diagram
- Interaction Flow Diagram
- Development Dependency Map

---

# W02
## 09. 07. – 09. 13.
### 주간 목표
**색 센서, 광원, microcontroller 등 핵심 하드웨어 후보를 조사하고 비교한다.**

### 세부 작업
1. Color sensor 후보 조사
   - RGB sensor
   - color sensor
   - 필요 시 spectral sensor
   - interface 방식(I2C/SPI)
   - sampling speed
   - dynamic range
   - 크기
   - 가격
   - 라이브러리 지원 여부

2. Controlled illumination 구조 조사
   - white LED
   - LED ring
   - diffuser 필요 여부
   - sensor와 LED의 거리
   - 외부광 차단 구조

3. Microcontroller 후보 선정
   - Arduino 계열
   - ESP32 계열
   - 기타 소형 board
   - ADC / I2C / audio output 가능 여부 확인

4. Audio 출력 방식 조사
   - buzzer
   - small speaker
   - I2S DAC
   - headphone output
   - 내장 synth / sampled sound 중 어느 방식이 적합한지 비교

5. 물리 입력 방식 조사
   - rotary dial
   - tactile button
   - sampling trigger
   - tip contact 방식

6. 부품 조달 가능성 확인
   - 재고
   - 배송기간
   - 대체 부품 존재 여부

### 완료 기준
- 각 subsystem별로 최소 2개 이상의 후보 비교
- 최종 구매 후보와 예비 후보가 각각 정해져 있어야 함
- 필요한 부품 목록과 예상 비용이 정리되어 있어야 함

### 산출물
- Hardware Candidate Comparison Table
- Bill of Materials v1
- Sensor / LED / MCU 1차 선정안
- 구매 목록 및 대체 부품 목록

---

# W03
## 09. 14. – 09. 20.
### 주간 목표
**최종 하드웨어 구조를 결정하고, 최소 단위의 sensor reading을 성공시킨다.**

### 세부 작업
1. 부품 수령 및 초기 점검
   - sensor 정상 작동 확인
   - MCU 통신 확인
   - LED 출력 확인

2. sensor raw data 획득
   - 기본 예제 코드 실행
   - 각 channel 값 출력
   - sampling interval 확인

3. 동일 색 반복 측정
   - 동일 위치 20회 측정
   - 값의 평균 / 표준편차 기록

4. 거리 영향 확인
   - sensor–surface distance 변화
   - tip 접촉 여부에 따른 차이 확인

5. 조명 영향 확인
   - room light only
   - LED only
   - room light + LED
   - 외부광 차단 조건 비교

6. 최종 sensing geometry 초안 결정
   - sensor 위치
   - LED 위치
   - tip 길이
   - 표면과의 거리

### 완료 기준
- MCU에서 sensor raw value를 안정적으로 읽을 수 있어야 함
- 동일 색 반복 측정 데이터가 저장되어야 함
- 이후 calibration 실험에 사용할 sensing geometry가 정해져 있어야 함

### 산출물
- Sensor Test Log
- Raw Measurement Dataset #1
- Sensing Geometry Draft
- Wiring Diagram v1

---

# W04
## 09. 21. – 09. 27.
### 주간 목표
**측정 오차의 원인을 파악하고, 안정적인 색 측정 조건을 만든다.**

### 세부 작업
1. Repeatability test
   - 동일 sample 반복 측정
   - 날짜/시간을 달리해 반복
   - 위치를 약간 이동해 반복

2. Illumination test
   - 다른 실내 조명 환경 비교
   - LED 밝기 변화
   - diffuser 유무 비교

3. Distance test
   - tip 길이 및 표면 거리 변화
   - contact / near-contact 비교

4. Surface property test
   - matte surface
   - glossy surface
   - dark surface
   - light surface

5. sensor saturation / low-light 문제 확인
   - 지나치게 밝은 표면
   - 지나치게 어두운 표면

6. 이상치 처리 방식 결정
   - 측정 실패 threshold
   - retry 여부
   - 평균값 사용 여부
   - 여러 sample averaging 여부

### 완료 기준
- 측정 안정성을 해치는 주요 변수가 최소 2–3개 이상 식별되어 있어야 함
- 가장 안정적인 LED / 거리 / sampling 조건이 정해져 있어야 함
- 반복 측정 시 raw value 분산이 허용 가능한 수준인지 판단할 수 있어야 함

### 산출물
- Measurement Stability Report
- Error Source List
- Sampling Condition Specification
- Hardware Geometry v2

---

# W05
## 09. 28. – 10. 04.
### 주간 목표
**Calibration procedure를 만들고, 측정값을 비교 가능한 값으로 정리한다.**

### 세부 작업
1. Calibration reference 준비
   - 가능하면 표준 color chart 또는 일정한 색 sample set 확보
   - 최소 8–12개 색 기준 확보

2. calibration 방식 설계
   - white reference
   - black reference
   - channel normalization
   - 필요 시 gain compensation

3. calibration 전/후 비교
   - 동일 sample 측정
   - channel 변화 비교
   - 반복 측정 오차 비교

4. 색 공간 변환 코드 초안
   - raw sensor → RGB
   - RGB → XYZ
   - XYZ → CIELAB

5. calibration parameter 저장 방식 구현
   - startup 시 calibration
   - fixed parameter 사용
   - device별 저장 여부 결정

6. calibration 실패 상황 정리
   - sensor drift
   - LED instability
   - extreme surface

### 완료 기준
- calibration 전후 성능 차이를 수치로 비교할 수 있어야 함
- 최소한 CIELAB 값 또는 유사한 perceptual color representation까지 변환 가능해야 함
- 이후 reference–sample comparison에 사용할 데이터 구조가 정의되어 있어야 함

### 산출물
- Calibration Code v1
- Calibration Dataset
- RGB/XYZ/LAB Conversion Module
- Calibration Procedure Document

---

# W06
## 10. 05. – 10. 11.
### 주간 목표
**기준색과 대상색을 저장하고 비교하는 알고리즘을 완성한다.**

### 세부 작업
1. Reference color 저장 기능
   - 버튼 입력
   - 현재 측정값 저장
   - reference 변경 기능
   - 저장 성공 feedback

2. Sample color 측정 기능
   - tip contact 또는 버튼 trigger
   - measurement acquisition
   - averaging
   - error filtering

3. 색 차이 계산
   - RGB Euclidean distance
   - CIELAB ΔE
   - 필요 시 ΔE76 / ΔE2000 비교

4. component별 difference 추출
   - lightness difference
   - chroma difference
   - hue-related difference

5. test color set 구성
   - 매우 유사
   - 중간 정도 차이
   - 매우 큰 차이
   - 밝기만 다른 경우
   - hue만 다른 경우

6. difference ordering 확인
   - 사람이 보기에도 가까운 색 순서와 계산 결과가 일관되는지 확인

### 완료 기준
- reference와 sample을 연속적으로 측정할 수 있어야 함
- sample마다 color difference 값이 실시간 계산되어야 함
- 최소 10개 이상의 test sample에서 결과 ordering을 확인해야 함

### 산출물
- Reference/Sample Module
- Color Difference Module
- Test Color Dataset #1
- Difference Comparison Report

---

# W07
## 10. 12. – 10. 18.
### 주간 목표
**색 차이를 소리로 변환하는 mapping 후보를 설계하고 실제 음원으로 구현한다.**

### 세부 작업
1. sonification parameter 후보 정리
   - pitch
   - loudness
   - timbre
   - roughness
   - harmonic density
   - modulation rate
   - noise amount

2. color parameter와 sound parameter의 mapping 후보 작성
   - overall difference
   - hue difference
   - lightness difference
   - chroma difference

3. mapping 후보 최소 3개 제작
   - 단일 parameter 중심
   - 다중 parameter 중심
   - 단계형(discrete)
   - 연속형(continuous)

4. reference state 정의
   - 동일색에 가까울 때 어떤 소리가 나는지
   - silence 사용 여부
   - neutral tone 사용 여부

5. sound sample 생성
   - 동일한 color dataset을 각 mapping에 적용
   - 결과 비교

6. 내부 평가 기준 작성
   - 구별 가능성
   - 직관성
   - 학습 난이도
   - 피로도
   - 연속성

### 완료 기준
- 최소 3개의 mapping을 실제로 들을 수 있어야 함
- 각 mapping의 장단점을 비교표로 작성해야 함
- W08에 구현할 1–2개의 최종 후보가 선정되어야 함

### 산출물
- Sonification Mapping Table
- Mapping Prototype A/B/C
- Sound Sample Set #1
- Mapping Evaluation Sheet

---

# W08
## 10. 19. – 10. 25.
### 주간 목표
**선정한 sonification mapping을 실시간 시스템으로 구현하고 튜닝한다.**

### 세부 작업
1. 실시간 sound generation 구현
   - MCU 또는 PC prototype
   - latency 측정
   - continuous update 여부 확인

2. mapping range normalization
   - ΔE 최소/최대 범위
   - extreme value clipping
   - non-linear scaling 검토

3. 음향 parameter 튜닝
   - 너무 작은 차이는 구별 가능한지
   - 너무 큰 차이에서 소리가 과도하게 변하지 않는지
   - 사용자에게 불쾌한 주파수 대역 회피

4. 단일 차이 test
   - lightness only
   - hue only
   - chroma only

5. 복합 차이 test
   - 여러 color dimension이 동시에 변할 때 혼동 여부 확인

6. mapping 최종 선택
   - 1차 user feedback 또는 동료 평가 가능
   - 최종 mapping 하나 선정

### 완료 기준
- sample 측정 후 sound가 자동으로 생성되어야 함
- 색 차이가 증가할 때 sound 변화가 일관되어야 함
- final mapping 하나가 정해져 있어야 함

### 산출물
- Real-time Sonification Module
- Mapping vFinal Candidate
- Latency Log
- Sound Mapping Test Report

---

# W09
## 10. 26. – 11. 01.
### 주간 목표
**사용자가 손으로 조작할 수 있는 physical interaction을 구현한다.**

### 세부 작업
1. Reference button 구현
   - tactile feedback 확인
   - short press / long press 필요 여부 결정

2. Dial 구현
   - 10-step indexing
   - mode switching 또는 preset function 정의
   - tactile marker 추가 검토

3. Sampling trigger 구현
   - tip contact
   - button press
   - mechanical switch
   - 최종 방식 결정

4. feedback hierarchy 정리
   - reference 저장 완료
   - sample 측정 완료
   - error
   - reset
   - low confidence reading

5. speaker / earphone output 연결
   - volume
   - noise
   - amplifier 필요 여부

6. breadboard → handheld layout 전환
   - component placement
   - battery 위치
   - cable routing

### 완료 기준
- 사용자가 PC keyboard 없이 reference 저장과 sample 측정을 수행할 수 있어야 함
- 각 physical control의 기능이 겹치지 않아야 함
- 최소한 손에 들 수 있는 형태로 subsystem이 배치되어야 함

### 산출물
- Physical Control Prototype
- Interaction State Diagram
- Hardware Layout v1
- Interaction Demo Video #1

---

# W10
## 11. 02. – 11. 08.
### 주간 목표
**모든 subsystem을 하나의 end-to-end prototype으로 통합한다.**

### 세부 작업
1. sensing module 통합
2. calibration module 통합
3. reference/sample comparison 통합
4. sonification 통합
5. button / dial / trigger 통합
6. audio output 통합
7. power supply 통합
8. 전체 state machine 작성
   - idle
   - set reference
   - sample
   - process
   - sound feedback
   - error
   - reset

9. latency 측정
   - trigger → sensor
   - sensor → calculation
   - calculation → sound

10. 연속 사용 stress test
   - 20–30회 연속 측정
   - memory leak / crash / sensor failure 확인

### 완료 기준
- Reference → Sample → Comparison → Sound가 한 번의 흐름으로 동작해야 함
- PC는 debugging 용도 외에는 필수적이지 않아야 함
- 최소 20회 연속 작동 시 치명적 오류가 없어야 함

### 산출물
- Integrated Prototype v1
- State Machine Diagram
- Latency Test
- Bug / Issue List

---

# W11
## 11. 09. – 11. 15.
### 주간 목표
**기술적 검증과 사용자 과제를 통해 prototype의 실제 성능을 평가한다.**

### 세부 작업
1. Technical Validation
   - 동일 색 반복 측정
   - calibration 안정성
   - 주변광 변화
   - 거리 변화
   - 표면 재질 변화
   - ΔE ordering consistency

2. Interaction Validation
   - reference 설정 시간
   - sample 측정 시간
   - 전체 task completion time
   - operation error
   - reset / reference change 혼동 여부

3. Perceptual Task #1
   - A/B 중 reference에 가까운 색 선택

4. Perceptual Task #2
   - 3개 sample을 가까운 순서대로 배열

5. Perceptual Task #3
   - 여러 sample 중 가장 가까운 색 찾기

6. Training test
   - training 전
   - 간단한 mapping 설명 후
   - training 후

7. qualitative feedback
   - 어떤 소리가 구별하기 쉬웠는가
   - 어떤 조작이 불편했는가
   - 반복 사용 시 피로한가
   - reference 기능이 이해되는가

### 완료 기준
- 최소한의 정량 데이터와 정성 피드백이 모두 확보되어야 함
- 기술적 문제와 UX 문제를 분리해서 정리해야 함
- W12에 수정할 항목의 우선순위가 정해져 있어야 함

### 산출물
- Technical Validation Dataset
- User Task Result
- Error Analysis
- Revision Priority List

---

# W12
## 11. 16. – 11. 22.
### 주간 목표
**테스트 결과를 반영하여 최종 prototype과 시연용 결과물을 완성한다.**

### 세부 작업
1. W11 결과 기반 우선순위 수정
   - 가장 치명적인 technical issue 먼저 해결
   - 이후 interaction issue 수정
   - 마지막으로 aesthetic refinement

2. sensor/calibration fine tuning
3. sound mapping fine tuning
4. latency 개선
5. button / dial / trigger 조작감 조정
6. housing / enclosure 정리
   - tip alignment
   - sensor 고정
   - LED leakage 방지
   - cable 정리
   - 배터리 고정

7. final demo scenario 확정
   - reference 색 설정
   - sample 3개 비교
   - 가장 가까운 색 찾기
   - 결과 확인

8. 최종 영상 촬영
9. 최종 발표자료용 figure 작성
10. 향후 개선점 정리
   - 더 정확한 sensor
   - calibration 자동화
   - 더 정교한 mapping
   - 실제 target user 대상 평가
   - miniaturization

### 완료 기준
- demo 시나리오를 처음부터 끝까지 반복 수행할 수 있어야 함
- 하드웨어가 이동 중 쉽게 분해되지 않아야 함
- 핵심 기능이 영상으로 명확히 시연되어야 함
- technical limitation과 다음 단계가 정리되어 있어야 함

### 산출물
- **Color Pipette Functional Prototype vFinal**
- Final Demo Video
- Final Test Report
- Final Presentation Material
- Technical Documentation
- Future Work List

---

# Weekly Milestones at a Glance

| Week | 핵심 Milestone |
|---|---|
| **W01** | 요구사항 및 전체 architecture 확정 |
| **W02** | 하드웨어 후보 비교 및 구매 |
| **W03** | sensor raw reading 성공 |
| **W04** | 안정적 measurement condition 확정 |
| **W05** | calibration 및 color-space conversion 완료 |
| **W06** | reference–sample comparison 구현 |
| **W07** | sonification 후보 3개 제작 |
| **W08** | real-time sonification 확정 |
| **W09** | physical interaction 구현 |
| **W10** | end-to-end prototype 통합 |
| **W11** | technical + user validation |
| **W12** | final prototype 및 demo 완성 |

---

# Final Deliverables

1. Functional Color Pipette Prototype
2. Color Sensing Module
3. Controlled Illumination Module
4. Calibration Pipeline
5. Reference / Sample Comparison Algorithm
6. Real-time Sonification Module
7. Physical Button / Dial / Sampling Interface
8. Integrated Handheld Prototype
9. Technical Validation Dataset
10. User Task Result
11. Final Demo Video
12. Final Presentation & Documentation

---

# 핵심 일정 관리 원칙

## 1. W05 전에는 sound design에 과도하게 시간을 쓰지 않는다.
센서 값이 안정되지 않으면 이후 mapping 평가가 무의미해질 수 있다.

## 2. W08 전에는 housing을 최종 고정하지 않는다.
센서, LED, speaker, button layout이 바뀔 수 있으므로 enclosure는 integration 직전에 고정한다.

## 3. W10까지 반드시 end-to-end prototype을 만든다.
완성도와 관계없이 W10에는 전체 흐름이 동작해야 W11–W12를 테스트와 개선에 사용할 수 있다.

## 4. W11에는 새로운 기능을 추가하지 않는다.
이 시점부터는 검증과 오류 수정에 집중한다.

## 5. W12의 목표는 “더 많은 기능”이 아니라 “안정적인 시연”이다.
