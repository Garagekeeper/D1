#pragma once

#include <Windows.h>
#include <stdlib.h>
#include <iostream>

// Creature의 Transformatoin과 관련한 상수
const double EnemyMoveBaseSpeed = 1.0;
const double PlayerMoveBaseSpeed = 2.0;
const double RotationSpeed = 100.0;


// 목표로하는 화면 버퍼의 크기
const int TargetWidth = 165;
const int TargetHeight = 45;

// 순수한 게임 화면의 버퍼크기
const int GameSceneWidth = 138;
const int GameSceneHeight = 34;

// 콘솔창의 목표 크기
const int TargetScreenWidth = 1550;
const int TargetScreenHeight = 900;


// 하얀색 글자와, 배경색을위한 상수
const int SCREEN_TEXT_COLOR_WHITE = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
const int SCREEN_BACKGROUND_COLOR_WHITE = BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE;


// Creature State,Anim과 관련한 상수ㄷ,ㄹ
const double AnimDelay = 0.2;
const double AnimBlinkSpeed = 10.0;
const double DeathAnimDuration = 0.5;
const double MaxIdleTime = 1.0;
const int BlinkFrequency = 2;

// 적이 플레이어를 감지하는 거리
const double SightRange = 5;
// 탈출하기 위한 열쇠 수
const int KeyCountForExit = 3;
// 어떤 칸에 몬스터가 소환될 확률
const float EnemySpawnRate = 0.1f;

const double PHI = 3.14159265358979323846;


// 프레임에 맨 처음에 키의 입력상태를 저장하는 구조체
struct FKeyState
{
	bool QKey = false;

	bool LeftArrowDown = false;
	bool LeftArrowUP = true;

	bool RightArrowDown = false;
	bool RightArrowUP = true;
	
	bool UpArrowWasDown = false;
	bool UpArrowDown = false;
	bool UpArrowUP = true;
	
	bool DownArrowWasDown = false;
	bool DownArrowDown = false;
	bool DownArrowUP = true;
	
	bool KEYSpaceWasDown = true;
	bool KEYSpaceDown = false;
	bool KEYSpaceUp = false;
	
	bool KEYEscapeWasDown = false;
	bool KEYEscapeDown = false;
	
	bool KEYW = false;
	bool KEYD = false;
	bool KEYS = false;
	bool KEYA = false;
	bool KEYR = false;
};

// 퍼즈 메뉴의 인덱스를 위한 열거형
enum class EPauseMenu
{
	None = 0,
	Resume,
	Exit,
	EPauseMenuLen
};

// 메인 메뉴의 인덱스를 위한 열거형
enum class EMainMenu
{
	None = 0,
	StartGame,
	ExitGame,
	EMainMenuLen
};

// 죽은 화면의 인덱스를 위한 열거형
enum class EDeathMenu
{
	None = 0,
	GotoMain,
	EDeathMenuLen,
};

enum class EGameState
{
	BeforeGame,
	InGame,
	Pause,
};

// 맵에 배치될수 있는 요소들을 담은 열거형
enum class Env
{
	EMPTY = 0,
	WALL = 1,
	KEY = 2,
	EXIT = 3,
	ENEMY = 4,
	PLAYER = 9,
};

