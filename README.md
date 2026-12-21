# Color Pipette

<img src="20261220_marble_logo.png" alt="Color Pipette — Hear the difference." width="360">

같은 이름으로 부르는 두 파랑은 어떻게 다르게 들릴까? Color Pipette는 색상·채도·명도의 차이를 소리로 바꾸어, 색을 직접 보지 않고도 두 색을 비교할 수 있는지 탐구하는 프로젝트입니다.

[날짜별 전체 목록](INDEX.md) · [원래 파일명과 정리 경로](FILES.csv) · [프로젝트 기획서](20260907_project_plan_ko.md) · [실험 설계와 예비 결과](20261209_poster_figures/experiment_and_findings.svg)

## 같은 파랑 두 개를 들어보기

1. 저장소를 내려받고 [HSL Studio](20261127_hsl_studio.html)를 브라우저에서 엽니다. 기기 없이 시작할 수 있습니다.
2. 초기 설정인 **H 240° · S 85% · L 40%**에서 **한 번 듣기**를 누릅니다. 채도만 35%로 낮추고 다시 들어 보세요. 관악기 소리에 섞이는 숨소리가 달라집니다.
3. **초깃값 복원**을 누르고 명도를 20%에서 80%로 바꿔 보세요. 이번에는 타악기 소리의 변화를 들을 수 있습니다.

HSL Studio에서 색상각은 음높이, 채도는 관악기와 숨소리의 비율, 명도는 킥·톰·스네어의 혼합에 대응합니다. 버전마다 매핑이 다릅니다. 예를 들어 NE3 실시간 시안은 색상을 일곱 기준색 중 가까운 음으로 표현합니다.

## 용도별 시작점

| 하고 싶은 작업 | 시작할 파일 |
| --- | --- |
| 한 축씩 변화하는 소리 듣기 | [HSL Studio](20261127_hsl_studio.html) · [짧은 시연 영상 3편](20261202_hsl_scale_demos) |
| 색과 악기의 대응 바꾸기 | [다중 모드 v5.2](20261102_multimode_v5_2/index.html) · [Sound Studio v5.3](20261102_sound_studio_v5_3.html) |
| 악기 소리의 시작과 타악기 비교 | [Attack Lab](20261106_attack_lab.html) · [Percussion Lab](20261106_percussion_lab.html) · [프리셋 30종](20261106_audio_presets_30/README_KO.md) |
| 웹캠으로 색 읽기 | [웹캠 v4.2](20261016_arduino_v4_2/reference_code/ColorPipette_Webcam.html) · [Colab 버전](20261016_arduino_v4_2/ColorPipette_v42_Webcam_Colab.ipynb) |
| 아두이노 센서 연결 | [Uno와 TCS3200](20261016_arduino_v4_2/docs/Quick_Start_KO.md) · [XIAO와 TCS34725](20261026_xiao_web_audio_v5/hardware/WIRING.md) |
| 피펫형 외장 검토 | [P1 조립 안내](20261105_enclosure_p1/README_KO.md) · [미리보기](20261105_enclosure_p1/preview.png) · [STL](20261105_enclosure_p1/STL) · [STEP](20261105_enclosure_p1/STEP) |
| 수업용 15색칩 활동 | [사용법](20261118_class_pilot_15/README_KO.txt) · [색칩 인쇄](20261118_class_pilot_15/ColorPipette_15_ColorChips_A4.pdf) · [음원 재생기](20261118_class_pilot_15/ColorPipette_Class_Audio_Player.html) |
| 소리로 10개 색칩 정렬 | [웹 실험 v2](20261202_gradient_test_v2/index.html) · [실험 절차와 파일 형식](20261202_gradient_test_v2/README.md) · [자극표](20261202_gradient_test_v2/research/presets.csv) |
| NE3 카메라의 연속음 시연 | [Live](20261209_ne3_live/NE3_1209_live.py) · [기준색 비교](20261209_ne3_reference/NE3_1209_reference.py) |
| 발표 구성 살펴보기 | [콘티](20261220_storyboard.html) · [대본](20261220_presentation_script.pdf) · [포스터 도판](20261209_poster_figures) |

## 로컬 실행

HTML 파일 링크는 저장소 안의 소스 경로입니다. 모듈을 사용하는 v5 앱과 웹캠 데모는 저장소 최상위 폴더에서 다음 명령으로 실행할 수 있습니다.

~~~bash
python3 -m http.server 8000 --bind 127.0.0.1
~~~

서버가 실행되는 동안 [HSL Studio](http://127.0.0.1:8000/20261127_hsl_studio.html), [웹캠](http://127.0.0.1:8000/20261016_arduino_v4_2/reference_code/ColorPipette_Webcam.html), [XIAO용 Web Audio](http://127.0.0.1:8000/20261026_xiao_web_audio_v5/web/), [그라디언트 테스트 v2](http://127.0.0.1:8000/20261202_gradient_test_v2/)를 브라우저에서 열 수 있습니다.

### NE3 실시간 데모

macOS와 Python 3.10 이상을 대상으로 만든 시안입니다. 아래 명령은 가상환경을 만들고 카메라 대신 테스트 색을 사용합니다.

~~~bash
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install numpy opencv-python sounddevice
python3 20261209_ne3_live/NE3_1209_live.py --self-test
python3 20261209_ne3_live/NE3_1209_live.py --demo --live
~~~

### 실험 데이터

그라디언트 테스트 v2는 5칩 연습 후 10칩 정렬 과제를 진행합니다. 결과 CSV는 기본적으로 참가자의 기기에 저장됩니다. 예시 자극표의 600행은 60개 문항 세트를 구성합니다. 수집기 사용은 선택 사항이며 동봉된 앱의 수집 URL은 비어 있습니다. 기존 수집기 예시의 허용 출처 설정은 배포 환경에 맞춰 확인하세요.

참가자별 응답·행동 로그, 연구 동의서와 심의 서류는 저장소에서 제외했습니다. 개인별 CSV를 저장소 밖에 보관할 수 있도록 기본 내보내기 파일명을 무시 목록에 등록했습니다.

## 파일과 버전

- 독립 파일과 기능 폴더는 `YYYYMMDD_기능` 형식입니다. 날짜는 한국 시간 기준 파일 저장일입니다. 배포일이나 실험일과 다를 수 있습니다.
- 웹 앱의 `index.html`, Arduino 스케치와 폴더의 이름, 음원 경로, CAD 생성 스크립트의 상대 경로를 유지했습니다. 테스트 버전이나 과제 번호에 따라 서로 다른 경로가 필요한 사본은 각각 남겼습니다.
- 10월 7일 부저 스케치는 보관된 마크다운에서 이스케이프와 공백을 정리해 복원했습니다. 10월 8일 MIDI는 서식을 정리한 사본과 내용이 같은 v3 원본을 사용했습니다.
- NE3 기본판과 같은 내용의 사본, ZIP 외부에 따로 저장됐던 동일 파일은 [파일 대조표](FILES.csv)의 ‘동일 사본’ 열에서 확인할 수 있습니다.
- 작성자 연락처가 담긴 발표 원본과 포스터, 미발표 원고, 대용량 영상 편집 자료는 별도 보관합니다.

## 출처와 검증 범위

v4.2 패키지의 [라이선스](20261016_arduino_v4_2/LICENSE.txt)와 각 데모에 들어 있는 음원 출처를 유지했습니다. HSL Studio와 일부 학습 자료는 [FluidR3 GM 샘플](https://github.com/gleitz/midi-js-soundfonts)을 편집해 사용합니다. 세부 크레딧은 앱 안의 음원 정보와 [15색칩 안내](20261118_class_pilot_15/README_KO.txt)에 있습니다. [18색칩 음원](20261118_classroom_18_audio/README.txt)은 TimGM6mb로 제작했습니다.

v4.2의 C++·JavaScript 비교 테스트와 v5 매핑 테스트를 실행하고, NE3의 색 변환·음원 합성 함수와 P1 파일의 체크섬을 확인했습니다. 실제 보드와 카메라 연결, 실물 제작, 브라우저에서의 청취 및 사용자 평가 결과 재현은 확인 범위에 포함되지 않습니다.
