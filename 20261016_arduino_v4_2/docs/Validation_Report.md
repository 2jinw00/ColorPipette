# 검증 기록 — Color Pipette v4.2

검증일: 2026-10-16. 코드/시뮬레이션 검증과 실물 검증을 구분합니다.

| 항목 | 수행 내용 | 결과 |
|---|---|---|
| Arduino Uno R3 | Arduino CLI / Arduino AVR Boards 1.8.8 / arduino:avr:uno | 컴파일 통과; flash 17,100 / 32,256 bytes, static RAM 794 / 2,048 bytes |
| Arduino Nano classic | arduino:avr:nano:cpu=atmega328 | 컴파일 통과; flash 17,100 / 30,720 bytes, static RAM 794 / 2,048 bytes |
| 공통 알고리즘 | native C++와 JS에 1,200개 입력 시퀀스 전달 | 주파수 0.002Hz, 기타 수치 0.0001 허용오차 내 일치 |
| 경계/기준색 | 358→2, 2→358, 기준 스냅샷 불변, 무채색/암부, HSL 주요색 | 통과 |
| 오디오 | 192개 합성 조건, 유한성/피크, L gain 비율 | 통과 |
| 노트북 | 모든 Python code cell AST 검사, JSON 구조, 내장 JS syntax | 통과. 선택 CSV 분석 셀은 실측 파일 없이 실행하지 않음 |
| 브라우저 | Chromium headless + 가상 카메라에서 수동 재생, 기준 비교, 카메라 ROI, 정지, 카메라 해제, CSV | 통과 |
| 회로 자료 | CSV 핀→XML 네트 대조, 3.3V strap 분리, SVG/XML 파싱 | 통과 |

core 테스트의 전체 assertion 수는 12,526회입니다. 음원 파형 시험과 실제 청취 식별 성능은 다른 검사입니다. Chromium 가상 카메라 검증은 사용자의 실제 카메라 또는 Google Colab의 인증된 출력 iframe 검증을 대신하지 않습니다.

## 아직 수행하지 않은 검증

- 실물 Uno/Nano 업로드와 VS1053 재생, 센서 주파수 계측, 버튼 동작, 전원 소비전류
- 실제 웹캠의 노출/WB 고정 지원, 사용자의 Colab/브라우저 권한 동작
- 음향 출력 dBFS/SPL, 음원별 loudness 보정, 실제 피치 정확도, 파형 동등성
- 정답 색표 대비 측색 오차와 반복성
- KiCad 애플리케이션 내 import/ERC, PCB layout/DRC, 풋프린트/장착 치수, Gerber 검사
- 참가자 연구, 신뢰도/정확도/반응시간 평가

그래서 이 패키지는 **소프트웨어 구현과 설계 의뢰 자료가 준비된 연구 시제품**이며, 실물 제작 완료품 또는 제조 승인 도면은 아닙니다.

`validation_core.json`, `validation_browser.json`은 자동 검사 요약입니다. 브라우저·알고리즘 검사 소스도 포함했습니다. 실제 시험 후 이 문서와 `Bench_Acceptance.md`에 측정값을 추가해 버전을 고정하세요.
