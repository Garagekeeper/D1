#include <time.h>

#include "D1.h"
#include "GameEngine.h"


int main()
{
	srand(static_cast<unsigned int>(time(0)));

	while (true)
	{
		GameEngine::StartEngine();
		GameEngine* Engine = GameEngine::GetInstance();
		Engine->Init();
		Engine->GameRun();
		if (Engine->GetIsExitComplete())
		{
			Engine->ClearEngine();
			break;
		}
		Engine->ClearEngine();
	}

	printf("게임 종료!");

	/*

	최적화
	움직임 + 회전 시 프레임 드랍 보완 방법
	2. 회전 연산(삼각함수)의 오버헤드 체크
	3. DeltaTime 독립성 및 입력 루프 분리

	//Done
		적 class 만들기(완)
		적 움직이게 (현재 패트롤 완, MoceTo Target with A* 까지 완)
		// 스프라이트 변경은 죽을때만, 나머지 경우는 깜빡이는 것만
		적 피격 스프라이트 (완)
		적 스프라이트 색 넣기(완)
		적이 죽었을때 스프라이트 변경(완)
		적이 죽었을때 격자, 벡터에서 삭제 (완)
		벽쪽으로가면 스프라이트가 짤리는 현상
		- 적이 정수 좌푤를가질때 벽에 반쯤 파묻히는 현상이었는데, 길 찾기시 0.5를 더해줘서 중심으로 다니게 조절함

		히트스캔 판정 연결(완)
		공격 스프라이트 만들기(완)
		플레이어 피격 만들기(구현하긴 했는데, 화면 전체를 덮을지 체커 무늬로 할지 .. 별로 맘에 안들어서 적용 안할듯)
		플레이어 사망 화면 만들기
			- 메인으로 돌아가기
		플레이어 사망시 유다희 화면 만들기
		플레이어 사망 화면 꾸미기

		게임 클리어 화면 만들기
		- 메인으로

		기록 쓰기, 불러오기 완료

		미니맵(맵, 플레이어 완)
			HUD꾸미기

	//TODO

	시작할 때 플레이어 이름 입력받기
	플레이어 이름 HUD에 띄우기

	미니맵에 오브젝트 표시하기
	게임 클리어 조건 만들기

	게임 클리어 화면 만들기
		- 최고기록 표시하기

	게임내 오브젝트 배치
		- 깃발 (클리어)
		- 열쇠 (클리어 조건)
	
	

	적절한 레벨 디자인 하기 (AI 힘 빌리기)

	



	void Renderer::DrawPlayerHud(WorldManager* World)
{
	FPlayer* Player = World->GetPlayer();
	std::wstring Name = Player->GetName();
	int HP = Player->GetHp();
	int Keys = World->GetAcquiredKeys();
	int Score = Player->GetScore();

	// 테두리가 있는 세련된 HUD 문자열 생성
	wchar_t HudBuffer[128];
	swprintf_s(HudBuffer, L" ╔════════════════════════════════════════════════════════════╗ ");
	PrintString(0, HEIGHT - 4, HudBuffer, FOREGROUND_GREEN);

	swprintf_s(HudBuffer, L" ║ NAME: %-10s │ HP: %3d/100 │ KEYS: %d/2 │ SCORE: %05d ║ ",
			   Name.c_str(), HP, Keys, Score);
	PrintString(0, HEIGHT - 3, HudBuffer, FOREGROUND_GREEN | FOREGROUND_INTENSITY);

	swprintf_s(HudBuffer, L" ╚════════════════════════════════════════════════════════════╝ ");
	PrintString(0, HEIGHT - 2, HudBuffer, FOREGROUND_GREEN);
}

bool WorldManager::CheckExitCondition()
{
	FPos PPos = GetPlayerPos();
	int pX = static_cast<int>(PPos.X);
	int pY = static_cast<int>(PPos.Y);

	// 1. 열쇠 오버랩 및 획득 처리
	if (WorldMap[pY][pX] == 2)
	{
		AcquiredKeys++;
		WorldMap[pY][pX] = 0; // 맵에서 열쇠 제거 (바닥으로 변환)
		Player->AddScore(500); // 열쇠 획득 점수 부여
	}

	// 2. 깃발(탈출구) 도달 및 클리어 조건 검사 (열쇠 2개 필요)
	const int RequiredKeys = 2;
	if (WorldMap[pY][pX] == 3)
	{
		if (AcquiredKeys >= RequiredKeys)
		{
			IsClear = true;
			return true;
		}
		else
		{
			// 열쇠가 부족할 때 HUD 등에 경고를 띄우기 위한 상태값 처리 가능
		}
	}

	IsClear = false;
	return false;
}

void WorldManager::HandleClear()
{
	int FinalScore = Player->GetScore();
	std::wstring PlayerName = Player->GetName();
	int HighScore = 0;
	std::wstring HighScoreName = L"None";

	// 1. 기존 최고 기록 파일 읽기
	std::wifstream ReadFile("HighScore.txt");
	if (ReadFile.is_open())
	{
		ReadFile >> HighScoreName >> HighScore;
		ReadFile.close();
	}

	// 2. 현재 스코어가 최고 스코어보다 높다면 갱신
	if (FinalScore > HighScore)
	{
		HighScore = FinalScore;
		HighScoreName = PlayerName;

		std::wofstream WriteFile("HighScore.txt");
		if (WriteFile.is_open())
		{
			WriteFile << PlayerName << L" " << FinalScore;
			WriteFile.close();
		}
	}

	// 3. 연출을 가미한 텍스트 UI 렌더링 화면
	system("cls");
	std::wcout << L"==================================================\n";
	std::wcout << L"      🎉 MISSION CLEAR - 탈출에 성공했습니다! 🎉     \n";
	std::wcout << L"==================================================\n\n";
	std::wcout << L"  [ 플레이어 기록 ]\n";
	std::wcout << L"  - 이  름: " << PlayerName << L"\n";
	std::wcout << L"  - 점  수: " << FinalScore << L" 점\n";
	std::wcout << L"  - 시  간: " << AmountTime << L" 초\n\n";
	std::wcout << L"--------------------------------------------------\n";
	std::wcout << L"  [ 🏆 영예의 최고 기록 🏆 ]\n";
	std::wcout << L"  - 플레이어: " << HighScoreName << L"\n";
	std::wcout << L"  - 최고 점수: " << HighScore << L" 점\n";
	std::wcout << L"==================================================\n";
	std::wcout << L"아무 키나 누르면 메인 메뉴로 돌아갑니다...";

	_getwch(); // 키 입력 대기

	GameEngine::GetInstance()->SetIsExit(true);
	GameEngine::GetInstance()->SetGameState(EGameState::BeforeGame);

	WorldMap =
{
	{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}, // 0
	{1,2,0,0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,3,1}, // 1  <- [1,1] 첫 번째 열쇠, [1,22] 최종 탈출 깃발
	{1,1,1,0,1,0,1,1,0,1,0,1,1,1,0,1,0,1,1,1,1,1,0,1}, // 2
	{1,0,0,0,0,0,1,0,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,1}, // 3  <- [3,3] 적 배치 추천 (코너 기습)
	{1,0,1,1,1,1,1,0,1,1,1,1,0,1,1,1,1,1,1,1,0,1,0,1}, // 4
	{1,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,1,0,1}, // 5
	{1,0,1,0,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1,0,1,0,1}, // 6
	{1,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,1,0,1,0,0,0,1}, // 7  <- [7,6] 방 형태의 넓은 중앙 광장 영역
	{1,1,1,0,1,0,1,1,0,1,1,1,1,1,1,1,0,1,0,1,1,1,0,1}, // 8
	{1,0,0,0,1,0,1,2,0,0,0,0,0,0,0,1,0,1,0,0,0,1,0,1}, // 9  <- [9,7] 두 번째 열쇠 숨겨진 방
	{1,0,1,1,1,0,1,1,1,1,1,1,1,1,0,1,0,1,1,1,0,1,0,1}, // 10
	{1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,1,0,1,0,1}, // 11 <- [11,7] 적 순찰 구역 설정에 최적
	{1,0,1,0,1,1,1,1,1,1,1,1,0,1,0,1,1,1,0,1,0,1,0,1}, // 12
	{1,0,1,0,1,0,0,0,0,0,0,1,0,1,0,0,0,1,0,1,0,1,0,1}, // 13
	{1,0,1,0,1,0,1,1,1,1,0,1,0,1,1,1,0,1,0,1,0,1,0,1}, // 14
	{1,0,0,0,0,0,1,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,1}, // 15
	{1,1,1,1,1,1,1,0,0,1,1,1,1,1,0,1,1,1,1,1,1,1,0,1}, // 16
	{1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1}, // 17 <- [17,3] 우회로 기로
	{1,0,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1}, // 18
	{1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1}, // 19
	{1,0,1,0,1,1,1,0,1,1,1,1,1,1,1,1,1,1,0,1,1,1,0,1}, // 20
	{1,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1}, // 21 <- [21,2] 플레이어 스타트 지점 (안전 구역)
	{1,0,1,0,0,0,1,0,0,0,1,0,1,0,1,0,1,0,0,0,0,1,0,1}, // 22
	{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}  // 23
};

// GameEngine 진입부 또는 Main 함수 예시
void GameEngine::InitEngine()
{
	std::wstring PlayerName;
	system("cls");
	std::wcout << L"=========================================\n";
	std::wcout << L"    C++ 콘솔 3D 레이캐스터 게임 엔진     \n";
	std::wcout << L"=========================================\n";
	std::wcout << L"플레이어의 이름을 입력하세요: ";
	std::wcin >> PlayerName;

	// 입력받은 이름을 WorldManager를 통해 플레이어 객체에 세팅
	World->GetPlayer()->SetName(PlayerName);
}
*/

}
