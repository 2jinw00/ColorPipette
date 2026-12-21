# Color Pipette · 소리 그라디언트 테스트

`index.html` 하나에 실험 화면, 프리셋 60개, 플루트 샘플과 오디오 합성 코드가 들어 있습니다. 브라우저로 파일을 열어 바로 연습할 수 있습니다. 참가자에게 보낼 때는 아래처럼 GitHub Pages에 올리세요.

## GitHub Pages에 올리기

1. GitHub의 `아이디.github.io` 저장소를 엽니다. 처음 만드는 경우 GitHub 사용자 이름과 같은 이름을 사용해 `아이디.github.io`라는 저장소를 만드세요.
2. 새 사이트는 `main` 브랜치 맨 위에 `index.html`을 올리고 커밋합니다. 이미 운영하는 사이트라면 `gradient/index.html`로 올리면 기존 홈페이지를 계속 쓸 수 있습니다.
3. 브랜치에서 처음 배포할 때 **Settings → Pages → Build and deployment**에서 **Deploy from a branch → main → /(root) → Save**를 선택합니다. 기존 사이트가 이미 다른 방식으로 배포된다면 그 사이트의 게시 폴더에 같은 파일을 넣습니다.
4. 배포가 끝나면 `https://아이디.github.io/` 또는 `https://아이디.github.io/gradient/`를 엽니다. 화면에서 검은 재생 칩을 눌러 브라우저 음량을 점검하세요.

ZIP에서 웹에 올릴 파일은 `index.html` 하나입니다. `research/presets.csv`는 연구자용 자극 목록이며, `collector/Code.gs`는 중앙 수집을 설정할 때 사용합니다. 참가자 응답 CSV는 연구자가 관리하는 곳에 보관하세요.

[GitHub Pages 개요](https://docs.github.com/en/pages/getting-started-with-github-pages/what-is-github-pages) · [게시 브랜치 설정](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site)

## 한 세션의 흐름

- **입장**. 소리 확인 후 참가자 이름 또는 연구용 ID를 입력합니다.
- **튜토리얼**. H → S → L 순으로 각 축의 칩 5개가 한 개씩 나타납니다. 1.8초 소리를 끝까지 들으면 다음 칩으로 갈 수 있습니다. 각 단계에서 축과 수치가 보이고 다시 들을 수 있습니다.
- **본시험**. H, S, L 각각 20세트 중 3세트를 비복원 추출합니다. 9세트를 섞은 다음 각 문제의 10개 자극을 A–J에 무작위로 배정합니다. 문항에는 축과 정렬 방향을 표시합니다. 칩은 모두 검은색이며 알파벳은 칩을 다시 찾기 위한 표식입니다. 본시험에서는 HSL 값과 정답을 표시하지 않습니다.
- **조작**. 칩을 눌러 듣고 답안 칸으로 드래그합니다. 배열에서 재청취·이동할 수 있고 위의 칩 영역으로 끌어 돌려놓을 수 있습니다. 탭이나 키보드로도 정렬할 수 있습니다. 칩을 선택한 뒤 칸 번호를 누르거나 숫자 키 1–9, 0(10번)을 누릅니다.
- **제출**. 열 칸이 모두 채워지면 제출할 수 있습니다. 각 답안은 제출 시 확정됩니다. 새로고침한 경우 같은 기기와 브라우저에서 **이어하기**를 누르면 프리셋, 칩 배정, 배열이 복구됩니다. 브라우저가 임시 저장을 차단하면 한 탭에서 완료해야 합니다.
- **완료**. 답안 CSV 다운로드를 자동으로 한 번 요청합니다. 완료 화면에서 답안과 행동 로그를 각각 다시 받을 수 있습니다. 공용 기기에서는 필요한 CSV를 받은 뒤 **다음 참가자 시작**을 눌러 방금 완료한 기록을 정리하세요.

## 자극과 실험 조건

본시험은 원래 HSL Studio와 같은 전체 혼합음을 사용합니다. H는 0–360°에 걸쳐 플루트 음높이 C4–C5, S는 플루트와 숨소리의 비율, L은 드럼 음색(킥 → 톰 → 스네어)을 제어합니다. S=75/85/95%에서 플루트 대 숨소리 RMS 비율은 각각 1:1, 2:1, 4:1입니다. 같은 L에서는 S를 바꿔도 드럼 레벨이 일정합니다.

각 축은 아래 4개 구간과 다른 두 축의 고정값 조합 5개를 교차해 총 20세트를 구성합니다. 각 세트의 열 칩에는 시작값과 끝값이 포함되며 간격은 (끝−시작)/9입니다. HSL 수치 간격을 균등하게 설정했습니다. 지각상의 난이도는 참가자 응답으로 평가할 수 있습니다.

| 축 | 프리셋 01–05 | 06–10 | 11–15 | 16–20 |
|---|---|---|---|---|
| H(°) | 0–270, 간격 30 | 24–294, 간격 30 | 30–210, 간격 20 | 60–195, 간격 15 |
| S(%) | 5–95, 간격 10 | 12–84, 간격 8 | 24–96, 간격 8 | 73–100, 간격 3 |
| L(%) | 5–95, 간격 10 | 14–86, 간격 8 | 20–83, 간격 7 | 26–80, 간격 6 |

`research/presets.csv`에 60세트 × 10칩 = 600개 자극의 실제 HSL 값과 정답 순위를 담았습니다. H는 증가하는 색상각 순서이고, 모든 문항은 360° 경계를 넘지 않습니다. 같은 참가자 안에서는 각 축이 정확히 3번 나오며, 참가자 간 프리셋 노출 횟수는 무작위 추출에 따라 달라집니다.

## CSV로 결과 읽기

두 파일 모두 UTF-8 BOM과 머리글을 포함합니다. `session_id`는 한 번의 응시를 식별합니다. 같은 이름으로 다시 시작해도 다른 세션입니다. 시간을 UTC ISO 8601 형식으로 기록하고 기기의 시간대 및 UTC 오프셋(분)을 함께 저장합니다.

| 파일 | 한 행의 단위 | 주요 열 |
|---|---|---|
| `*_answers.csv` | 세션 × 문항 × 칩 1개, 완료 세션당 90행 | 참가자·시각, `question`, `axis`, `preset_id`, `chip_id`, `h_deg`, `s_pct`, `l_pct`, `correct_rank`, `response_rank`, `play_count` |
| `*_events.csv` | 한 번의 행동 | `event_index`, `at_utc`, `since_start_ms`, `phase`, `event`, `chip_id`, `from_position`, `to_position`, `board_after`, `input_method` |

- `rank_error`는 제출 순위 − 정답 순위입니다. +2는 해당 칩을 정답보다 두 칸 뒤에 놓았다는 뜻입니다. `absolute_rank_error`는 방향을 제외한 오차, `correct_position`은 정확히 일치하면 1입니다.
- `trial_exact_count`는 정확한 위치의 칩 수(0–10), `trial_inversions`는 순서가 뒤바뀐 칩 쌍의 수(0–45), `trial_pair_accuracy`는 45개 칩 쌍 중 상대적 순서가 맞는 비율, `trial_spearman_rho`는 정답 순위와 응답 순위의 Spearman 상관계수(−1~1)입니다.
- `trial_wall_ms`는 문항 제시부터 제출까지의 경과시간으로, 쉬거나 다른 탭에 머문 시간도 포함합니다. 행동 로그의 `page_hidden`, `page_visible`, `resume`으로 중단 여부를 살펴볼 수 있습니다.
- `play`는 재생을 시작한 이벤트이고, 다음 칩을 먼저 들은 경우에는 `play_interrupt`도 기록합니다. `place`와 `return`에서 위치 0은 위쪽 칩 영역, 1–10은 답안 칸입니다. `board_after`는 이동 후 왼쪽부터 오른쪽까지의 칩 ID이며 빈 칸은 밑줄입니다.
- 튜토리얼은 행동 로그에만 포함됩니다. 두 파일을 연결할 때는 `session_id` 기준으로 묶고, 본시험 칩별로 연결할 때는 `phase=test`로 제한한 뒤 `question`과 `chip_id`를 함께 사용하세요.
- 문항 단위 지표는 같은 문항의 칩 10행에 반복됩니다. 축별 성적을 비교할 때는 먼저 **세션·문항당 1행**으로 줄입니다. 같은 참가자의 반복 측정이라는 점도 분석에 반영하세요.

여러 사람의 답안 파일을 한 폴더에 모은 뒤 Python에서 읽는 예입니다.

```python
from pathlib import Path
import pandas as pd

files = sorted(Path("results").glob("*_answers.csv"))
chips = pd.concat((pd.read_csv(f, dtype={"participant": str, "session_id": str},
                               encoding="utf-8-sig") for f in files), ignore_index=True)
chips = chips.drop_duplicates(["session_id", "question", "chip_id"])
trials = chips.drop_duplicates(["session_id", "question"])
by_axis = trials.groupby(["session_id", "participant", "axis"], as_index=False).agg(
    n_questions=("question", "size"),
    mean_spearman=("trial_spearman_rho", "mean"),
    mean_pair_accuracy=("trial_pair_accuracy", "mean"),
)
```

## 선택 사항 · 여러 기기에서 연구자 시트로 자동 수집

기본 설정은 참가자 기기에 CSV를 내려받습니다. 원격 참가자의 결과를 한 개의 비공개 Google 스프레드시트에 모으려면 다음 설정을 한 번 진행합니다.

1. 연구자 계정에서 빈 Google 스프레드시트를 만들고 **확장 프로그램 → Apps Script**를 엽니다. ZIP의 `collector/Code.gs`를 붙여 넣습니다.
2. 스크립트 처음의 `ALLOWED_ORIGIN`을 실제 사이트의 주소(예: `https://myname.github.io`)로 바꿉니다. `/gradient/` 같은 경로와 마지막 슬래시는 제외합니다.
3. 편집기에서 `setupCollector`를 한 번 실행해 권한을 승인하고 수집 시트 3개를 만듭니다.
4. **배포 → 새 배포 → 웹 앱**에서 실행 주체를 **나**, 접근 권한을 참가자가 접속할 수 있는 **모든 사용자**로 설정합니다. 배포된 웹 앱의 `/exec` 주소를 복사합니다. 조직 계정에서 익명 웹 앱을 허용하지 않는 경우 기본 CSV 전달 방식을 사용할 수 있습니다.
5. `index.html`에서 `const COLLECTOR_URL = "";`를 찾아 따옴표 안에 그 주소를 붙여 넣고 GitHub에 커밋합니다. 수집 코드와 응답 시트를 GitHub에 따로 올릴 필요는 없습니다.
6. 배포된 페이지를 **독립된 탭**에서 열어 시험용 ID로 한 번 완료하세요. 완료 화면에 **연구자에게 전송 완료**가 뜨고, 스프레드시트에 해당 답안 90행과 행동 로그가 들어왔는지 확인하세요. 원본 시트의 공유 권한은 연구자에게만 둔 채 수집할 수 있습니다.

`CP_answers_v1`에 모든 참가자의 답안이 쌓이고 `CP_events_v1`에 행동 로그가 쌓입니다. 각 탭에서 **파일 → 다운로드 → CSV**를 선택하면 해당 데이터 전체를 한 파일로 내보낼 수 있습니다. `CP_sessions_v1`은 저장 상태 장부입니다. 수집 중에는 원본 탭을 정렬하거나 행을 삭제하지 말고, 분석은 내보낸 CSV 또는 복사한 시트에서 진행하세요. 같은 세션을 다시 전송해도 중복 행을 추가하지 않으며 연결 실패 시 완료 화면에서 다시 전송하거나 CSV를 받을 수 있습니다.

[Google Apps Script 웹 앱 배포 안내](https://developers.google.com/apps-script/guides/web)
