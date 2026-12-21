# Color Pipette v5.1 – Standalone HTML Audio Simulator

## 시작하기

`index.html` 파일을 Chrome, Edge, Safari 등 최신 브라우저로 엽니다. 웹 서버나 인터넷 접속, 외부 라이브러리는 필요하지 않습니다.

1. **▶ 소리 시작**을 누릅니다. 브라우저 자동재생 제한 때문에 사용자 클릭이 필요합니다.
2. Hue / Saturation / Lightness 슬라이더를 조절하면 음향이 변합니다.
3. Lightness A/B에서 두 명도 값을 정한 후 **A 듣기**와 **B 듣기**를 번갈아 누릅니다. 두 값 모두 현재 Hue와 Saturation을 공유합니다.
4. 하단 7개 악기 버튼을 눌러 **같은 피치 E4 / 채도 100% / EQ 0dB** 조건에서 모사 음색을 비교합니다.
5. **색상 미리보기 숨기기**를 켜면 시각 정보에 의존하지 않고 들을 수 있습니다.

## 변환 방식

- Hue: 0, 30, 60, 120, 180, 240, 285° 비등간격 기준점. 두 이웃 악기 모사음 사이를 `cos(πt/2)` / `sin(πt/2)`의 equal-power crossfade로 혼합. 285→360→0도 경계에서도 순환.
- Hue Cyclic Pitch: `midi(H)=64+5*sin(4π H / 360)`, `f=440*2^((midi-69)/12)`. 한 색상환에 피치 진동 2회이며 0=360도에서 값과 변화율이 모두 이어집니다.
- Saturation: 채도가 높으면 Hue 악기 중심, 낮으면 band-limited noise 중심. 완전 무채색의 명도 정보가 사라지지 않도록 neutral carrier가 있습니다.
- Lightness: high-shelf EQ 1.6 kHz, 이득 `-14+26L` dB. 음높이를 변경하지 않습니다.
- Audio Only: 컴퓨터 브라우저의 출력 장치(스피커, 이어폰, 헤드폰)를 사용합니다.

## 주의 사항

- 악기 이름(Trumpet/Kalimba/Flute/Cello/Clarinet/Marimba/Oboe)은 **음향 모사 대상 라벨**입니다. 현재 음원은 수학적으로 합성한 실험용 음색으로 실제 악기 녹음·SoundFont가 아닙니다. 악기 식별력은 검증되지 않았습니다.
- EQ는 출력 레벨과 청각적 음색에도 영향을 주므로 Hue, L의 지각적 독립성을 보장하지 않습니다.
- 모사 음색의 상호 혼합이 항상 평탄한 라우드니스를 보장하지 않습니다. 실제 사용자 연구 전 RMS/LUFS 보정과 음향/지각 실험이 필요합니다.
- 이 실험용 색상 좌표는 HSL 기반이며, 지각적으로 균등한 색공간이 아닙니다.
- 청취는 작은 음량으로 시작하세요.

## 기술 구성

- 단일 HTML 파일, 외부 종속성 없음
- Web Audio API (`AudioContext`, custom `PeriodicWave`, `BiquadFilterNode`, `AnalyserNode`)
- 색상환과 cyclic pitch 그래프, 실시간 주파수 스펙트럼 표시

## 내부 검증용 질문

- Hue와 S를 고정한 채 Lightness 20%와 80%가 분명히 다른가?
- Lightness를 바꾸어도 같은 악기로 지각되는가?
- S=0에서 검정, 회색, 흰색의 Lightness가 구별되는가?
- Hue=359°에서 Hue=0°로 넘어갈 때 음색과 피치가 끊어지지 않는가?

