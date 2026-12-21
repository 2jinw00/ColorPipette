# 재현 가능한 코드 검증
프로젝트 최상위에서 실행합니다. Node.js와 g++가 필요합니다.

```bash
mkdir -p build
g++ -std=c++11 -O2 tests/core_test.cpp -o build/core_test
node tests/test_core.cjs
```

브라우저 시뮬레이션은 선택 사항입니다. `npm install playwright`, `npx playwright install chromium` 후 `node tests/test_browser.cjs`를 실행합니다. 가상 카메라 테스트이며 물리 카메라나 Colab 권한 검증이 아닙니다. 실제 카메라 입력은 `reference_code/ColorPipette_Webcam.html`을 localhost HTTP로 열어 확인하세요.

Arduino IDE 컴파일 또는 CLI:
```bash
arduino-cli compile --fqbn arduino:avr:uno arduino/ColorPipette_v42
arduino-cli compile --fqbn arduino:avr:nano:cpu=atmega328 arduino/ColorPipette_v42
```
