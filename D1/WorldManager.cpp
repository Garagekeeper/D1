#include <queue>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <algorithm>

#include "WorldManager.h"
#include "Utils.h"
#include "GameEngine.h"
#include "Raycaster.h"

WorldManager::~WorldManager()
{
	delete Player;
	Player = nullptr;

	for (int i = 0; i < EnemyVec.size(); i++)
	{
		if (EnemyVec[i])
		{
			delete EnemyVec[i];
			EnemyVec[i] = nullptr;
		}
	}

	for (int i = 0; i < SpriteObjectVec.size(); i++)
	{
		if (SpriteObjectVec[i])
		{
			delete SpriteObjectVec[i];
			SpriteObjectVec[i] = nullptr;
		}
	}
}

void WorldManager::Init()
{

	ParseRecord(ReadClearRecords());

	// Game Loop
	WorldMap =
	{
			{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}, // 0
			{1,0,0,0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,1}, // 1  <- [1,1] 첫 번째 열쇠, [1,22] 최종 탈출 깃발
			{1,1,1,0,1,0,1,1,0,1,0,1,1,1,0,1,0,1,1,1,1,1,0,1}, // 2
			{1,0,0,0,0,0,1,0,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,1}, // 3  <- [3,3] 적 배치 추천 (코너 기습)
			{1,0,1,1,0,1,1,0,1,1,1,1,0,1,1,1,1,1,1,1,0,0,0,1}, // 4
			{1,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,1,0,1}, // 5
			{1,0,1,0,1,1,1,1,1,1,0,1,1,1,0,1,1,1,0,1,0,1,0,1}, // 6
			{1,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,0,1,0,1,0,0,0,1}, // 7  <- [7,6] 방 형태의 넓은 중앙 광장 영역
			{1,1,1,0,1,0,1,1,0,1,1,0,1,1,1,1,0,1,0,1,1,1,0,1}, // 8
			{1,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1}, // 9  <- [9,7] 두 번째 열쇠 숨겨진 방
			{1,0,1,1,1,0,1,1,1,0,1,1,1,1,0,1,0,1,1,1,0,1,0,1}, // 10
			{1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,1,0,1,0,1}, // 11 <- [11,7] 적 순찰 구역 설정에 최적
			{1,0,1,0,1,1,0,1,1,1,1,1,0,1,0,1,1,1,0,1,0,0,0,1}, // 12
			{1,0,1,0,1,0,0,0,0,0,0,1,0,1,0,0,0,1,0,1,0,1,0,1}, // 13
			{1,0,1,0,1,0,1,1,1,1,0,1,0,1,1,1,0,1,0,1,0,1,0,1}, // 14
			{1,0,0,0,0,0,1,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,1}, // 15
			{1,1,1,1,1,1,1,0,0,1,1,1,1,1,0,1,1,1,0,1,1,1,0,1}, // 16
			{1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1}, // 17 <- [17,3] 우회로 기로
			{1,0,1,1,1,0,1,1,0,1,1,1,1,1,0,1,0,1,1,0,1,1,1,1}, // 18
			{1,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1}, // 19
			{1,0,1,0,1,1,1,0,1,1,1,1,1,1,0,1,1,1,0,1,1,1,0,1}, // 20
			{1,9,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1}, // 21 <- [21,2] 플레이어 스타트 지점 (안전 구역)
			{1,0,1,0,0,0,1,0,0,0,1,0,1,0,1,0,1,0,0,0,0,1,0,1}, // 22
			{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}  // 23
	};

	CreatureMap = std::vector<std::vector<std::list<Creature*>>>(mapWidth, std::vector<std::list<Creature*>>(mapHeight, std::list<Creature*>()));
	SpawnObject();

	// Pause Loop
	PauseMenuIndex = EPauseMenu::Resume;
	MainMenuIndex = EMainMenu::StartGame;
	DeathMenuIndex = EDeathMenu::GotoMain;

}

void WorldManager::UpdateBeforeGameLoop()
{
	FKeyState KeyState = GameEngine::GetInstance()->GetInputManager()->GetKeyState();
	if (KeyState.KEYSpaceDown)
	{
		HandleMainMenu();
	}
	else if (KeyState.DownArrowDown)
	{
		int CurrentIndex = static_cast<int>(MainMenuIndex);
		int UpperBound = static_cast<int>(EMainMenu::EMainMenuLen);
		if (CurrentIndex + 1 >= UpperBound)
		{
			MainMenuIndex = EMainMenu::StartGame;
		}
		else
		{
			MainMenuIndex = static_cast<EMainMenu>(CurrentIndex + 1);
		}
	}
	else if (KeyState.UpArrowDown)
	{
		int CurrentIndex = static_cast<int>(MainMenuIndex);
		int LowerBound = static_cast<int>(EMainMenu::None);
		if (CurrentIndex - 1 <= LowerBound)
		{
			MainMenuIndex = EMainMenu::ExitGame;
		}
		else
		{
			MainMenuIndex = static_cast<EMainMenu>(CurrentIndex - 1);
		}
	}
}

void WorldManager::UpdateGameLoop()
{
	if (GetIsPlayerDead())
	{
		UpdateOnPlayerDeath();
	}
	else if (IsClear)
	{
		UpdateOnClear();
	}
	else
	{
		PlayerUpdate();
		EnemiesUpdate();
		CheckExitCondition();
		AmountTime += GameEngine::GetInstance()->GetDeltaTime();
	}
}

void WorldManager::UpdatePauseLoop()
{
	FKeyState KeyState = GameEngine::GetInstance()->GetInputManager()->GetKeyState();
	if (KeyState.KEYSpaceDown)
	{
		HandlePuaeMenu();
	}
	else if (KeyState.DownArrowDown)
	{
		int CurrentIndex = static_cast<int>(PauseMenuIndex);
		int UpperBound = static_cast<int>(EPauseMenu::EPauseMenuLen);
		if (CurrentIndex + 1 >= UpperBound)
		{
			PauseMenuIndex = EPauseMenu::Resume;
		}
		else
		{
			PauseMenuIndex = static_cast<EPauseMenu>(CurrentIndex + 1);
		}
	}
	else if (KeyState.UpArrowDown)
	{
		int CurrentIndex = static_cast<int>(PauseMenuIndex);
		int LowerBound = static_cast<int>(EPauseMenu::None);
		if (CurrentIndex - 1 <= LowerBound)
		{
			PauseMenuIndex = EPauseMenu::Exit;
		}
		else
		{
			PauseMenuIndex = static_cast<EPauseMenu>(CurrentIndex - 1);
		}
	}
}

void WorldManager::PlayerUpdate()
{
	Player->Update(this);
}

void WorldManager::EnemiesUpdate()
{
	// 죽은 Enemy WolrdManger에서 일괄 삭제
	// Ondead에서는 죽었다고 표시만
	// 여기서 순회해서 표시된 아이들을 지움
	int EnemySize = static_cast<int>(EnemyVec.size());
	for (int i = EnemySize -1; i >= 0; i--)
	{
		// 죽은 상태이면
		if (EnemyVec[i]->GetState() == ECreatureState::Dead)
		{
			// 격자 정보에서 지우기
			FPos CurrPos = EnemyVec[i]->GetTransform()->GetPos();
			std::list<Creature*>& CurrList = CreatureMap[static_cast<int>(CurrPos.Y)][static_cast<int>(CurrPos.X)];
			auto itr = std::find(CurrList.begin(), CurrList.end(), EnemyVec[i]);
			if (itr != CurrList.end())
			{
				CurrList.erase(itr);
			}

			// 할당 해제
			delete EnemyVec[i];
			EnemyVec[i] = nullptr;

			// 적 정보 리스트에서 삭제
			EnemyVec.erase(EnemyVec.begin() + i);
		}
		else
		{
			//시야각 안에있는 적들만 Update();
			if (EnemyVec[i]->GetIsInSight())
				EnemyVec[i]->Update(this);

			EnemyVec[i]->SetIsInSight(false);
		}
	}
}

void WorldManager::UpdateOnPlayerDeath()
{
	FKeyState KeyState = GameEngine::GetInstance()->GetInputManager()->GetKeyState();
	if (KeyState.KEYSpaceDown)
	{
		HandleDeathMenu();
	}
	else if (KeyState.DownArrowDown)
	{
		int CurrentIndex = static_cast<int>(DeathMenuIndex);
		int UpperBound = static_cast<int>(EDeathMenu::EDeathMenuLen);
		if (CurrentIndex + 1 >= UpperBound)
		{
			DeathMenuIndex = EDeathMenu::GotoMain;
		}
		else
		{
			DeathMenuIndex = static_cast<EDeathMenu>(CurrentIndex + 1);
		}
	}
	else if (KeyState.UpArrowDown)
	{
		int CurrentIndex = static_cast<int>(DeathMenuIndex);
		int LowerBound = static_cast<int>(EDeathMenu::None);
		if (CurrentIndex - 1 <= LowerBound)
		{
			DeathMenuIndex = EDeathMenu::GotoMain;
		}
		else
		{
			DeathMenuIndex = static_cast<EDeathMenu>(CurrentIndex - 1);
		}
	}
}

void WorldManager::UpdateOnClear()
{
	FKeyState KeyState = GameEngine::GetInstance()->GetInputManager()->GetKeyState();
	if (KeyState.KEYSpaceDown)
	{
		WriteRecord(Player->GetScore(), Player->GetName());
		HandleClear();
	}
}

void WorldManager::SpawnEnemy(FPos EnemyPos)
{
	FCreatureBaseStat EnemyStat = { 10, 200, 200 };

	FVec EnemyDirVec = { 0.0, -1.0 };
	double PlaneSize = 0.66;
	FTransform EnemyTranform{ EnemyPos, EnemyDirVec, PlaneSize };

	FSprite EnemySprite =
	{
		0,
		0,
		TargetHeight / (float)2,
		FOREGROUND_GREEN | FOREGROUND_RED,
		{
			{
				{
				L"  ▒▒▒▒▒▒▒▒  ",
				L" ▒▒▒▒▒▒▒▒▒▒ ",
				L"▒▒▒▒▓▒▒▓▒▒▒▒",
				L"▒▒▒▒▓▒▒▓▒▒▒▒",
				L"▒▒▒▒▓▒▒▓▒▒▒▒",
				L"▒▒▒▒▒▒▒▒▒▒▒▒",
				L"▒▒▒▒▒▒▒▒▒▒▒▒",
				L"▒▒▒▒▒▒▒▒▒▒▒▒",
				L"▒▓▒▒▒▒▒▒▒▒▓▒",
				L"▒▒▓▒▒▒▒▒▒▓▒▒",
				L" ▒▒▓▓▓▓▓▓▒▒ ",
				L"  ▒▒▒▒▒▒▒▒  ",
				}
			},

			{
				L"  ▒▒▒▒▒▒▒▒  ",
				L" ▒▒▒▒▒▒▒▒▒▒ ",
				L"▒▒▒▒▓▒▒▓▒▒▒▒",
				L"▒▒▒▒▓▒▒▓▒▒▒▒",
				L"▒▒▒▒▓▒▒▓▒▒▒▒",
				L"▒▒▒▒▒▒▒▒▒▒▒▒",
				L"▒▒▓▓▓▓▓▓▓▓▒▒",
				L"▒▒▓░░░░░░▓▒▒",
				L"▒▒▓░░░░░░▓▒▒",
				L" ▒▓░░░░░░▓▒ ",
				L" ▒▓▓▓▓▓▓▓▓▒ ",
				L"  ▒▒▒▒▒▒▒▒  ",
			},

			{
				L"  ▒▒▒▒▒▒▒▒  ",
				L" ▒▒▒▒▒▒▒▒▒▒ ",
				L"▒▒▒▒▓▒▒▓▒▒▒▒",
				L"▒▒▒▒▓▒▒▓▒▒▒▒",
				L"▒▒▒▒▓▒▒▓▒▒▒▒",
				L"▒▒▒▒▒▒▒▒▒▒▒▒",
				L"▒▒▒▒▒▒▒▒▒▒▒▒",
				L"▒▒▒▒▒▒▒▒▒▒▒▒",
				L"▒▒▒██████▒▒▒",
				L"▒▒▒██████▒▒▒",
				L" ▒▒▒▒▒▒▒▒▒▒ ",
				L"  ▒▒▒▒▒▒▒▒  ",
			},
			{
				{
				L"  ▒▒▒▒▒▒▒▒  ",
				L" ▒▒▒▒▒▒▒▒▒▒ ",
				L"▒▒▓▒▓▒▒▓▒▓▒▒",
				L"▒▒▒▓▒▒▒▒▓▒▒▒",
				L"▒▒▓▒▓▒▒▓▒▓▒▒",
				L"▒▒▒▒▒▒▒▒▒▒▒▒",
				L"▒▒▒▒    ▒▒▒▒",
				L"▒▒▒      ▒▒▒",
				L"▒▒▒▒    ▒▒▒▒",
				L"▒▒▒▒▒▒▒▒▒▒▒▒",
				L" ▒▒▒▒▒▒▒▒▒▒ ",
				L"  ▒▒▒▒▒▒▒▒  ",
				}
			},
		}
	};

	

	//TODO null check
	auto NewEnemy = new FEnemy(EnemyStat, EnemyTranform, EnemySprite);
	CreatureMap[static_cast<int>(EnemyTranform.Pos.Y)][static_cast<int>(EnemyTranform.Pos.X)].push_back(NewEnemy);
	EnemyVec.push_back(NewEnemy);
}

void WorldManager::SpawnPlayer(FPos PlayerPos)
{
	FCreatureBaseStat PlayerStat = { 50, 100, 100 };
	FVec PlayerDirVec = { 0.0, -1.0 };
	double PlaneSize = 0.66;
	FTransform PlayerTranform =
	{
		PlayerPos,
		PlayerDirVec,
		PlaneSize
	};

	FSprite PlayerWeponHudSprite =
	{
		0,
		0,
		0,
		FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
		{
			{
				L"         ⠶        ",
				L"      ⡔⠉⠉⠉⠉⠉⢢     ",
				L"     ⢰⠁⠄⠄⠄⠄⠠⠈⡆    ",
				L"     ⡥⠭⢭⠉⠉⠉⡭⠭⢬    ",
				L"    ⣌⣀⣛⣸⣤⣤⣤⣇⣛⣀⣡   ",
				L"   ⣸⣉⣉⣉⣉⣉⣉⣉⣉⣉⣉⣉⣇  ",
				L"   ⡇⣿⣿⡞⠉⠉⠉⠉⠉⢳⣿⣿⢸  ",
				L"   ⡇⣿⣿⡇⠄⠄⠄⠄⠄⢸⣿⣿⢸  ",
				L"   ⡇⣿⣿⡇⠄⠄⠄⠄⠄⢸⣿⣿⢸  ",
				L"   ⡇⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⢸  ",
				L"    ⠙⢿⣿⣿⣿⣿⣿⣿⣿⡿⠋   ",
				L"     ⢸⣿⣿⣿⣿⣿⣿⣿⡇    ",
			},

			{
				L"     ⣿⣿⣿⣿⠶⣿⣿⣿⣿    ",
				L"  ⣿⣿⣿⣿⡔⠉⠉⠉⠉⠉⢢⣿⣿⣿⣿ ",
				L"  ⣿⣿⣿⢰⠁⠄⠄⠄⠄⠠⠈⡆⣿⣿⣿ ",
				L"  ⣿⣿⣿⡥⠭⢭⠉⠉⠉⡭⠭⢬⣿⣿⣿ ",
				L" ⣿⣿⣿⣌⣀⣛⣸⣤⣤⣤⣇⣛⣀⣡⣿⣿⣿",
				L" ⣿⣿⣸⣉⣉⣉⣉⣉⣉⣉⣉⣉⣉⣉⣇⣿⣿",
				L"   ⡇⣿⣿⡞⠉⠉⠉⠉⠉⢳⣿⣿⢸  ",
				L"   ⡇⣿⣿⡇⠄⠄⠄⠄⠄⢸⣿⣿⢸  ",
				L"   ⡇⣿⣿⡇⠄⠄⠄⠄⠄⢸⣿⣿⢸  ",
				L"   ⡇⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⠉⢸  ",
				L"    ⠙⢿⣿⣿⣿⣿⣿⣿⣿⡿⠋   ",
				L"     ⢸⣿⣿⣿⣿⣿⣿⣿⡇    ",
			}
		}
	};

	Player = new FPlayer(PlayerStat, PlayerTranform, PlayerWeponHudSprite);
}

void WorldManager::SpawnSpriteObject(FPos SpritePos)
{
	int SpriteX = static_cast<int>(SpritePos.X);
	int SpriteY = static_cast<int>(SpritePos.Y);
	FTransform SpriteTransform(SpritePos);
	FSprite ObjectSprite;

	switch (static_cast<Env>(WorldMap[SpriteY][SpriteX]))
	{

		case Env::KEY:
			ObjectSprite =
			{
				0,
				0,
				TargetHeight / (float)2,
				FOREGROUND_GREEN | FOREGROUND_RED,
				{
					{
						{
						L"      ▒▒▒▒▒   ",
						L"      ▒▒      ",
						L"      ▒▒▒▒▒   ",
						L"      ▒▒      ",
						L"      ▒▒      ",
						L"      ▒▒      ",
						L"      ▒▒      ",
						L"     ▒▒▒▒     ",
						L"    ▒▒  ▒▒    ",
						L"  ▒▒▒    ▒▒▒  ",
						L"    ▒▒  ▒▒    ",
						L"     ▒▒▒▒     ",
						}
					},
				}
			};
			break;
		case Env::EXIT:
			ObjectSprite =
			{
				0,
				0,
				TargetHeight / (float)2,
				FOREGROUND_RED,
				{
					{
						{
						L"     ▒▒      ",
						L"     ▒▒▒▒    ",
						L"     ▒▒▒▒▒   ",
						L"     ▒▒▒▒▒▒▒ ",
						L"     ▒▒▒▒▒▒▒▒",
						L"     ▓▓      ",
						L"     ▓▓      ",
						L"     ▓▓      ",
						L"     ▓▓      ",
						L"     ▓▓      ",
						L" ▓▓▓▓▓▓▓▓▓▓▓ ",
						L"▓▓▓▓▓▓▓▓▓▓▓▓▓",
						}
					},
				}
			};
			break;
	}


	SpriteObjectVec.push_back(new PObject(SpriteTransform, ObjectSprite));
}

void WorldManager::UpdateCreatureMap(FPos Before, FPos After, FEnemy* Target)
{
	if (static_cast<int>(Before.X) == static_cast<int>(After.X) && static_cast<int>(Before.Y) == static_cast<int>(After.Y))
		return;

	std::list<Creature*>& CurrList = CreatureMap[static_cast<int>(Before.Y)][static_cast<int>(Before.X)];
	auto itr = std::find(CurrList.begin(), CurrList.end(), Target);
	if (itr != CurrList.end())
	{
		CreatureMap[static_cast<int>(Before.Y)][static_cast<int>(Before.X)].erase(itr);
	}

	CreatureMap[static_cast<int>(After.Y)][static_cast<int>(After.X)].push_back(Target);
}

void WorldManager::HandlePuaeMenu()
{
	if (PauseMenuIndex == EPauseMenu::None || PauseMenuIndex == EPauseMenu::EPauseMenuLen)
		return;

	switch (PauseMenuIndex)
	{
		case EPauseMenu::None:
		case EPauseMenu::EPauseMenuLen:
			break;
		case EPauseMenu::Resume:
			GameEngine::GetInstance()->SetGameState(EGameState::InGame);
			break;
		case EPauseMenu::Exit:
			GameEngine::GetInstance()->SetIsExit(true);
			break;
	}

	PauseMenuIndex = EPauseMenu::Resume;
}

void WorldManager::HandleDeathMenu()
{
	if (DeathMenuIndex == EDeathMenu::GotoMain)
	{
		GameEngine::GetInstance()->SetIsExit(true);
		GameEngine::GetInstance()->SetGameState(EGameState::BeforeGame);
	}
}

void WorldManager::HandleMainMenu()
{
	if (MainMenuIndex == EMainMenu::None || MainMenuIndex == EMainMenu::EMainMenuLen)
		return;

	switch (MainMenuIndex)
	{
		case EMainMenu::None:
		case EMainMenu::EMainMenuLen:
			break;
		case EMainMenu::StartGame:
			GameEngine::GetInstance()->SetGameState(EGameState::InGame);
			break;
		case EMainMenu::ExitGame:
			GameEngine::GetInstance()->SetIsExit(true);
			GameEngine::GetInstance()->SetIsExitComplete(true);
			break;
	}

	MainMenuIndex = EMainMenu::StartGame;
}

void WorldManager::HandleClear()
{
	GameEngine::GetInstance()->SetIsExit(true);
	GameEngine::GetInstance()->SetGameState(EGameState::BeforeGame);
}

std::vector<FPos> WorldManager::FindPath(FPos InStartPos, FPos InDestPos, int InMaxDepth)
{
	const int DirLen = 8;
	int Dx[DirLen] = { 0, 1, 0, -1,1,1,-1,-1 };
	int Dy[DirLen] = { 1, 0, -1, 0,1,-1,1,-1 };
	std::priority_queue<PQNode> Pq;
	std::unordered_map<FPos, double> Best;
	std::unordered_map<FPos, FPos> Parent;

	FPos CurrentPos = { InStartPos.X, InStartPos.Y };
	FPos DestPos = { static_cast<int>(InDestPos.X) + 0.5f, static_cast<int>(InDestPos.Y) + 0.5f };
	FPos ClosestCellPos = { static_cast<int>(InStartPos.X) + 0.5f, static_cast<int>(InStartPos.Y) + 0.5f };

	// 현재 좌표에서 계산한 휴리스틱
	double ClosetHuristic = GetSqrDist(DestPos, CurrentPos);
	double Huristic = ClosetHuristic;
	// 시작 죄표를 우선순위 큐에 넣음
	Pq.push({ CurrentPos, Huristic, 1 });

	// 시작 좌표의 부모는 자기 자신
	Parent[CurrentPos] = CurrentPos;
	// 현재 좌표까지의 최적값
	Best[CurrentPos] = Huristic;

	while (!Pq.empty())
	{
		PQNode Node = Pq.top();
		Pq.pop();

		// 현재 노드 갱신
		CurrentPos = Node.Pos;

		//목적지 도달 시 종료
		if (CurrentPos.X == DestPos.X && CurrentPos.Y == DestPos.Y) break;
		// 탐색 깊이를 초과했으면 조기 종료
		if (Node.Depth > InMaxDepth) break;
		for (int i = 0; i < DirLen; i++)
		{
			FPos NextPos = { static_cast<int>(CurrentPos.X + Dx[i]) + 0.5f, static_cast<int>(CurrentPos.Y + Dy[i]) + 0.5f};
			if (!CanGo(NextPos)) continue;

			// 휴리스틱 갱신
			Huristic = GetSqrDist(DestPos, NextPos);

			// 한번도 안온 경우 
			if (Best[NextPos] == 0)
				Best[NextPos] = INT32_MAX;

			// 이미 이것보다 좋은 경로를 찾은 경우
			if (Best[NextPos] <= Huristic) continue;

			// 다음 좌표까지 최적값 기록
			Best[NextPos] = Huristic;

			// 여기까지 왔다는건, NextPos 까지 가는데 최단 Huristic으로 온것
			Pq.push({ NextPos, Huristic, Node.Depth + 1 });
			Parent[NextPos] = CurrentPos;

			// 경로가 갱신되면
			// 해당 좌표로 이동
			if (ClosetHuristic > Huristic)
			{
				ClosetHuristic = Huristic;
				ClosestCellPos = NextPos;
			}
		}
	}

	// Dest의 부모가 기록되지 않았으면
	// Depth 내에 Dest로 가는 경로를 찾지 못했으면
	if (Parent.find(DestPos) == Parent.end())
	{
		// 현재 경로들중 가장 huristic이 적인 곳을 목적지로 입력
		DestPos = ClosestCellPos;
	}

	return CalcPath(Parent, DestPos);
}

std::vector<FPos> WorldManager::CalcPath(std::unordered_map<FPos, FPos>& Parent, FPos DestPos)
{
	std::vector<FPos> Res;
	std::vector<FPos> ReverseRes;

	FPos Current = DestPos;
	int Cnt = 0;
	// 부모가 자기자신일 떄까지(시작 좌표까지)
	while (Parent[Current] != Current)
	{
		// 너무 긴 경로는 도중에 반환
		if (Cnt++ > 500) break;
		Res.push_back(Current);
		Current = Parent[Current];
	}

	Res.push_back(Current);
	ReverseRes = std::vector<FPos>(Res.rbegin(), Res.rend());


	return ReverseRes;
}

bool WorldManager::CanGo(FPos NextPos)
{
	int X = static_cast<int>(NextPos.X);
	int Y = static_cast<int>(NextPos.Y);

	if (X < 0 || X > mapWidth) return false;
	if (Y < 0 || Y > mapHeight) return false;
	if (WorldMap[Y][X] == static_cast<int>(Env::WALL)) return false;

	return true;
}

bool WorldManager::CheckExitCondition()
{
	bool Res = false;
	FPos CurrPos = GetPlayerPos();
	int CurrX = static_cast<int>(CurrPos.X);
	int CurrY = static_cast<int>(CurrPos.Y);

	if (WorldMap[CurrY][CurrX] == static_cast<int>(Env::EXIT) && KeyCount >= KeyCountForExit)
		Res = true;

	if (WorldMap[CurrY][CurrX] == static_cast<int>(Env::KEY))
	{
		KeyCount++;
		WorldMap[CurrY][CurrX] = static_cast<int>(Env::EMPTY);
		auto IndexItr = SpriteObjectVec.end();
		for (auto itr = SpriteObjectVec.begin(); itr != SpriteObjectVec.end(); itr++)
		{
			FTransform* Transform = (*itr)->GetTransform();
			FPos Pos = Transform->GetPos();
			// 오브젝트는 겹치지 않는다는 전제로 짜여진 구조
			if (static_cast<int>(CurrPos.X) == static_cast<int>(Pos.X) && static_cast<int>(CurrPos.Y) == static_cast<int>(Pos.Y))
				IndexItr = itr;
		}

		if (IndexItr != SpriteObjectVec.end())
		{
			SpriteObjectVec.erase(IndexItr);
		}
	}

	IsClear = Res;
	return Res;
}

std::string WorldManager::ReadClearRecords()
{
	std::ifstream InputFile(ClearRecordsPath);
	if (InputFile.is_open())
	{
		std::string FileTexts((std::istreambuf_iterator<char>(InputFile)), std::istreambuf_iterator<char>());

		InputFile.close();
		return FileTexts;
	}

	return std::string();
}

void WorldManager::WriteRecord(const int Score, const std::string Name)
{
	std::ofstream OutFile(ClearRecordsPath, std::ios::app);
	if (OutFile.is_open())
	{
		OutFile << Score << "," << GetAmountTime() << '\n';
	}
	else
	{
		printf("파일 생성 실패");
	}
}

void WorldManager::ParseRecord(std::string DataString)
{
	if (DataString.empty())
		return;

	std::stringstream Ss(DataString);
	std::string RowString;
	while (Ss >> RowString)
	{
		std::string Buf;
		std::vector<std::string> Info;
		std::stringstream Ss2(RowString);
		while (getline(Ss2, Buf, ','))
		{
			Info.push_back(Buf);
		}
		if (Info.size() > 0)
		{
			ClearRecordVec.push_back(make_pair(stoi(Info[0]), stof(Info[1])));
		}
	}

	//점수 내림차순, 시간 오름차순
	sort(ClearRecordVec.begin(), ClearRecordVec.end(),
		[](std::pair<int, float> A, std::pair<int, float> B) {
			if (A.first == B.first)
				return A.second < B.second;
			return A.first > B.first;
		});
}

void WorldManager::SpawnObject()
{
	int ExitCnt = 1;
	int KeyCount = KeyCountForExit;
	int RandX = 0;
	int RandY = 0;
	while(ExitCnt)
	{
		RandX = GetRandInt(mapWidth - 1);
		RandY = GetRandInt(mapHeight- 1);
		if (WorldMap[RandX][RandY] == static_cast<int>(Env::EMPTY))
		{
			WorldMap[RandX][RandY] = static_cast<int>(Env::EXIT);
			ExitCnt--;
		}
	}

	while (KeyCount)
	{
		RandX = GetRandInt(mapWidth - 1);
		RandY = GetRandInt(mapHeight - 1);
		if (WorldMap[RandX][RandY] == static_cast<int>(Env::EMPTY))
		{
			WorldMap[RandX][RandY] = static_cast<int>(Env::KEY);
			KeyCount--;
		}
	}



	// 격자 정보를 기반으로 개체 소환
	float Pivot = 0.5f;
	for (int i = 0; i < mapWidth; i++)
	{
		for (int j = 0; j < mapHeight; j++)
		{
			switch (static_cast<Env>(WorldMap[i][j]))
			{
				case Env::KEY:
				case Env::EXIT:
					SpawnSpriteObject(FPos{ j + Pivot, i + Pivot });
					break;
				case Env::ENEMY:
					SpawnEnemy(FPos{ j + Pivot, i + Pivot });
					break;
				case Env::PLAYER:
					SpawnPlayer(FPos{ j + Pivot, i + Pivot });
				case Env::EMPTY:
					if (GetRandRange() < EnemySpawnRate)
						SpawnEnemy(FPos{ j + Pivot, i + Pivot });
					break;
			}
		}
	}
}


