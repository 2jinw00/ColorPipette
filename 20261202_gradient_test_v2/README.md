# Color Pipette 그라디언트 테스트 v2

## 사이트 업데이트

1. ZIP을 풀고 맨 위의 `index.html`을 GitHub 저장소 `2jinw00/2jinw00.github.io`의 기존 `index.html` 자리에 올려 커밋합니다. 이 파일 하나에 음원과 실험 코드가 포함되어 있습니다.
2. GitHub Actions에서 최신 Pages 배포가 성공하면 [참가자 페이지](https://2jinw00.github.io/)를 엽니다. 시작 화면에 **본시험 · 문항 수 선택**이 표시되면 v2입니다.
3. v1로 시작한 사람이 아직 있다면 `legacy/index.html`도 함께 올립니다. 같은 브라우저의 `https://2jinw00.github.io/legacy/`에서 v1 기록을 마저 진행하거나 기존 CSV를 다시 받을 수 있습니다. v2는 v1과 별도로 진행 상황을 저장합니다.

## 참가자 흐름

- 이름 또는 ID를 입력하면 색상(H), 채도(S), 명도(L) 순서로 **5칩 배열 연습**을 합니다. 매 축의 두 기준음을 눌러 듣고, 무작위로 배정된 다섯 칩을 직접 정렬합니다. **배열 확인**을 누르면 내 배열과 정답을 비교할 수 있습니다. 틀려도 다음 축으로 넘어가거나 다시 배열할 수 있습니다.
- H 연습은 플루트만 재생합니다. S 연습은 같은 숨소리를 채도에 맞춰 강하게 → 약하게 재생합니다. L 연습은 킥 → 톰 → 스네어로 변하는 드럼만 재생합니다. 본시험은 이전 버전과 같은 전체 혼합음이며 채도 변화에 따른 드럼 감쇠는 없습니다.
- 연습 직후 본시험 길이를 선택합니다. 3·6·9·12·15문제는 각 축에서 각각 1·2·3·4·5문항을 비복원 추출합니다. 문항 순서와 칩 ID를 섞고, 한 문제에서는 두 축을 고정하고 남은 축만 균등한 간격으로 변화시킵니다. 전체 60세트에 대한 600개 HSL 자극은 `research/presets.csv`에 있습니다.
- 마우스나 터치로 끌어서 놓습니다. 칩을 누른 뒤 칸 번호를 눌러 배치할 수도 있습니다. 키보드는 Tab과 Enter로 칩을 선택한 후 1–9 또는 0(10번)을 누릅니다.
- 제출 후 하나의 UTF-8 CSV가 다운로드됩니다. 완료 화면에서 재다운로드할 수 있습니다. 기본 설정에서는 다운로드한 파일이 참가자 기기에 남습니다. 중앙 자동 수집을 켜려면 아래 설정이 필요합니다.

## 통합 CSV 읽기

맨 위에 문항 요약을 두고 그 아래에 칩별 답안과 시간순 행동을 담았습니다. 첫 열 `row_type`으로 필요한 줄을 필터링하세요. `session_id`는 응시 1회, `session_id + question`은 해당 본시험 문항을 식별합니다. `question_count`는 참가자가 고른 길이입니다.

| 행 종류 | 읽는 방법 |
|---|---|
| `trial` | 본시험 문항당 한 줄. `correct_order`와 `response_order`를 왼쪽에서 오른쪽으로 읽습니다. 정확히 맞은 칩 수와 순위 상관, 행동 횟수, 시간을 같은 줄에서 비교합니다. |
| `chip` | 본시험 칩당 한 줄. 제출한 순서로 정렬되어 있습니다. `correct_rank`와 `response_rank`는 1부터 시작합니다. `absolute_rank_error`는 몇 칸 틀렸는지 나타냅니다. 이 행의 행동 횟수는 해당 칩만 집계합니다. |
| `event` | 연습부터 완료까지 실제 기록된 행동 하나당 한 줄입니다. `phase=practice`는 5칩 연습, `phase=test`는 본시험입니다. `practice_check`에는 연습 정답과 제출 배열이 있습니다. 본시험에서 칩을 식별할 수 있는 행동에는 그 칩의 정답 순위와 **최종** 제출 순위가 들어갑니다. 그 순간의 배열은 `board_after`에 기록되며 밑줄은 빈칸입니다. |

### 시간과 행동의 정의

| 열 | 측정값 |
|---|---|
| `wall_s` | 문항 제시부터 제출까지 경과한 초. 탭을 떠난 시간도 포함합니다. |
| `visible_s` | 기록된 탭 숨김부터 다시 표시 또는 이어하기까지의 구간을 뺀 초. 탭이 보이는 동안 자리를 비운 시간은 포함됩니다. |
| `silent_visible_s_est` | 보이는 시간에서 재생 시작·중단·1.8초 클립 길이를 바탕으로 계산한 재생 구간을 뺀 추정 초. 음소거 여부나 참가자가 실제 생각한 시간을 측정하지 않습니다. |
| `first_place_visible_s` | 문항 제시부터 처음 칩을 놓기까지 탭이 보인 초. |
| `last_edit_to_submit_visible_s` | 마지막 배치 또는 꺼내기부터 제출까지 탭이 보인 초. |
| `plays` / `replays` | 재생 시작 횟수 / 같은 칩을 두 번째 이후로 재생한 횟수. 끝까지 듣기 전에 중단한 재생도 1회입니다. 드래그만으로 옮기면 재생 횟수는 오르지 않습니다. |
| `first_placements` / `repositions` | 처음 넣은 서로 다른 칩 수 / 이미 놓은 칩을 선택해 다른 칸으로 직접 옮긴 횟수. 다른 칩을 삽입할 때 자동으로 밀린 칩은 추가로 세지 않습니다. |
| `returns` / `reinsertions` | 답안에서 칩을 꺼낸 횟수 / 꺼냈던 칩을 다시 넣은 횟수. |
| `visibility_quality` | `logged_intervals`는 기록된 탭 전환을 반영했다는 뜻입니다. `resume_without_hide`는 숨김 기록 없이 재개된 구간이 있어 보인 시간이 길게 잡힐 수 있음을 뜻합니다. |

UTC 시각은 `at_utc`, `trial_started_utc`, `submitted_utc` 등에 밀리초 단위로 기록합니다. 한국 시각은 UTC+9입니다. 분석에서는 `trial` 행으로 문항별 통계를 내고 같은 지표가 반복되는 칩·이벤트 행을 함께 합산하지 마세요.

## 완료할 때마다 비공개 GitHub 저장소로 보내기

**GitHub Pages에서 파일을 실행하고, Google Apps Script가 서버에서 통합 CSV를 비공개 저장소에 씁니다.** 참가자는 GitHub 로그인이 필요 없습니다. 자격 증명은 연구자의 Apps Script 프로젝트에만 설정합니다.

1. 연구용 **비공개** GitHub 저장소를 만들고 README 등 최초 커밋 하나를 둡니다. 공개 사이트용 저장소와 분리합니다.
2. GitHub에서 **Settings → Developer settings → Personal access tokens → Fine-grained tokens**로 이동합니다. 대상 저장소 하나만 선택하고 **Repository permissions → Contents → Read and write**를 부여합니다. 발급값은 아래 스크립트 속성에 보관합니다.
3. Google에서 새 독립형 Apps Script 프로젝트를 만들거나 연구자 스프레드시트에서 **확장 프로그램 → Apps Script**를 엽니다. `collector/Code.gs`의 내용을 편집기에 넣습니다.
4. **프로젝트 설정 → 스크립트 속성**에 아래 세 항목을 입력합니다. `ALLOWED_ORIGIN`은 이미 `https://2jinw00.github.io`로 지정되어 있습니다.

   | 속성 이름 | 값 |
   |---|---|
   | `MODE` | `github` |
   | `GITHUB_REPO` | `소유자/비공개저장소명` |
   | `GITHUB_TOKEN` | 2단계에서 발급한 토큰 |

5. 편집기에서 `setupCollector`를 선택해 한 번 실행하고 권한을 승인합니다. 서버가 대상 저장소의 비공개 여부를 확인합니다.
6. **배포 → 새 배포 → 웹 앱**에서 **나로 실행**, **모든 사용자** 접근을 선택합니다. 배포 후 `/exec`로 끝나는 웹 앱 URL을 복사합니다.
7. 공개 사이트의 `index.html`에서 `const COLLECTOR_URL = "";`를 찾아 따옴표 안에 **웹 앱 URL만** 넣고 커밋합니다. 토큰은 HTML과 GitHub 커밋에 넣지 않습니다. v1에서 시트 수집을 사용했다면 v2 새 배포 URL을 사용하세요.
8. 배포된 페이지에서 연구용 ID로 3문제를 완료합니다. 화면의 **연구자에게 전송 완료**와 비공개 저장소의 `results/<session_id>.csv`를 함께 확인합니다. 완료할 때마다 세션별 파일 1개가 쌓입니다. 같은 세션을 재전송하면 파일 내용까지 확인해 중복 저장을 막습니다. 전송 확인에 실패하면 다시 전송하거나 다운로드한 CSV를 사용하세요.

**Google Sheets에 누적하려면** 연구자 스프레드시트에 연결된 프로젝트에서 `MODE=sheet`로 설정하고 5–8단계를 진행합니다. GitHub 속성은 필요 없습니다. **두 곳 모두** 사용하려면 연결된 프로젝트에 위 세 속성을 입력하되 `MODE=both`로 둡니다. 분석용 시트는 `CP_unified_v2` 하나입니다. `CP_receipts_v2`는 중복·부분 저장 복구에 사용하는 장부입니다. 수집 중에는 원본 시트의 행을 재정렬하거나 삭제하지 말고 필터 보기나 사본을 사용하세요. 익명 웹 앱 배포가 제한된 계정이라면 로컬 CSV 다운로드는 계속 사용할 수 있습니다.

[GitHub 파일 쓰기 API](https://docs.github.com/en/rest/repos/contents#create-or-update-file-contents) · [Apps Script 웹 앱](https://developers.google.com/apps-script/guides/web) · [Apps Script 속성](https://developers.google.com/apps-script/guides/properties)
