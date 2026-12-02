# DOOM MAN

엔진 없이 C++와 Win32 콘솔 API로 만든 1인칭 슈터입니다. 미로에서 적을 피하거나 쓰러뜨리며 열쇠 3개를 모으고 출구로 탈출합니다. 열쇠와 출구 위치는 판마다 바뀝니다.

[![플레이 영상](https://img.youtube.com/vi/Z5VuKJq9zns/0.jpg)](https://youtu.be/Z5VuKJq9zns)

## 조작

| 키 | 동작 |
|---|---|
| W / S | 앞 / 뒤로 이동 |
| A / D | 왼쪽 / 오른쪽으로 이동 |
| ← / → | 시점 회전 |
| Space | 사격, 메뉴 선택 |
| R | 재장전 |
| ↑ / ↓ | 메뉴 이동 |
| Esc | 일시 정지 |

## 빌드와 실행

Visual Studio 2022(v143 도구 집합)에서 `D1.sln`을 열고 빌드합니다. 외부 라이브러리는 쓰지 않습니다. 클리어 기록(점수, 걸린 시간)은 `D1/Data/ClearRecords.txt`에 저장됩니다.

## 구현 내용

### 벽: DDA 레이캐스팅

화면 세로줄마다 카메라 평면 위의 위치(-1~1)로 레이 방향을 정하고, DDA로 x, y 격자선 중 가까운 쪽을 한 칸씩 넘어가다 벽에서 멈춥니다. 높이는 플레이어까지의 거리가 아니라 카메라 평면까지의 수직 거리로 계산해서 어안 왜곡이 생기지 않습니다. 거리가 멀수록 `█ ▓ ▒ ░` 순으로 문자가 옅어지고 색도 어두워집니다.

같은 DDA 함수에 검사 대상만 적으로 바꿔 넘기면 히트스캔 사격 판정이 됩니다.

### 바닥: 가로줄 단위 계산

바닥은 화면 아래 절반을 가로줄 단위로 그립니다. 줄마다 (화면 높이 ÷ 2) ÷ (중앙에서 떨어진 줄 수)로 그 줄이 보는 바닥까지의 거리를 구하고, 시야 왼쪽 끝 레이가 닿는 맵 좌표부터 오른쪽으로 같은 간격씩 옮겨 가며 체크무늬 점을 찍습니다.

### 스프라이트 투영과 Z버퍼

적의 상대 위치에 방향 벡터와 카메라 평면으로 만든 2×2 행렬의 역행렬을 곱해 화면 기준의 좌우 값과 깊이를 구합니다. 깊이가 클수록 화면 가운데에 작게 그립니다.

벽을 그리면서 세로줄마다 벽까지의 거리를 Z버퍼에 남기고, 스프라이트는 그 줄의 벽보다 가까울 때만 그립니다. 스프라이트끼리는 거리순으로 정렬해 먼 것부터 그립니다.

### 더블 버퍼링

처음에는 콘솔 커서를 옮겨 가며 화면에 직접 그려서 평균 60 FPS를 넘기기 어려웠습니다. 지금은 모든 그리기 함수가 `CHAR_INFO` 배열에만 쓰고, 프레임 끝에 `WriteConsoleOutputW` 한 번으로 내보냅니다. 화면 버퍼 두 개를 `SetConsoleActiveScreenBuffer`로 번갈아 보여 주면서 평균 FPS가 약 2,000까지 올랐습니다.

이동과 회전에는 `QueryPerformanceCounter`로 구한 프레임 시간을 곱하기 때문에 FPS가 달라져도 속도는 같습니다.

### 적 AI

적은 Idle, Patrol, MoveToTarget, Attack, OnAttacked, OnDead, Dead 상태를 오가는 FSM으로 움직이고, 상태마다 다른 스프라이트를 씁니다. 플레이어 시야에 들어온 적만 갱신합니다.

## 코드 구조

| 클래스 | 역할 |
|---|---|
| `GameEngine` | 게임 루프, 프레임 시간, 게임 상태(시작 전, 진행, 일시 정지) 전환 |
| `InputManager` | 키 입력 수집 |
| `WorldManager` | 맵, 오브젝트 생성과 삭제, 열쇠와 탈출 조건, 기록 저장 |
| `Renderer` | 벽, 바닥, 스프라이트, HUD, 미니맵, 메뉴 그리기 |
| `Screen` | `CHAR_INFO` 버퍼와 화면 버퍼 두 개 관리 |
| `Raycaster` | DDA 레이캐스팅 |

화면에 놓이는 오브젝트는 모두 `PObject`를 상속하고, 움직이는 것은 `Creature`를 거쳐 플레이어와 적(`FEnemy`)이 됩니다.

## 관련 글

- [DDA (Digital Differential Analyzer)](https://garagekeeper.github.io/posts/DDA-Digital-Differential-Analyzer/)
- [바닥 레이캐스팅](https://garagekeeper.github.io/posts/floor-raycasting/)
- [스프라이트 캐스팅](https://garagekeeper.github.io/posts/Sprite-casting/)
