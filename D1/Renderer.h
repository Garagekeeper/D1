#pragma once
#include "Screen.h"
#include "Transform.h"

class WorldManager;

// 버퍼에 각종 요소를 그리는 클래스
class Renderer
{
private:
	std::vector<std::vector<bool>>			MiniMap;

public:

	/// <summary>
	/// 랜더러를 초기화하는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									Init(const WorldManager* World);

	/// <summary>
	/// 게임 플레이 중에 랜더링을 담당하는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									RenderGamePlay(const WorldManager* World);

	/// <summary>
	/// 일시정지 중에 랜더링을 담당하는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									RenderGamePause(const WorldManager* World);

	/// <summary>
	/// 게임 시작전에 랜더링을 담당하는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									RenderBeforeGame(const WorldManager* World);

	/// <summary>
	/// 화면 버퍼를 교체하는 함수(더블 버퍼링)
	/// </summary>
	void									RefreshScreen();

	/// <summary>
	/// 2D 격자맵을 그리는 함수 (현재는 사용하지 않음)
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									Draw2DGrid(const WorldManager* World);

	/// <summary>
	/// 바닥을 그리는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawFloor(const WorldManager* World);

	/// <summary>
	/// 3D격자맵을 그리는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									Draw3DGrid(const WorldManager* World);

	/// <summary>
	/// 벽을 그리는 함수 (RayCasting)
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawWall(const WorldManager* World);

	/// <summary>
	/// 상태 없이 스프라이트만 지닌 개체를 출력하는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawSprite(const WorldManager* World);

	/// <summary>
	/// 2D격자에서 플레이어를 그리는 함수 (현재는 사용하지 않음)
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawPlayer(const WorldManager* World);

	/// <summary>
	/// 3D격제에서 적을 그리는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawEnemy(const WorldManager* World);

	/// <summary>
	/// 게임과 관련한 정보를 출력하는(그리는)함수 (게임정보, 플레이어 정보)
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawInfo(const WorldManager* World);

	/// <summary>
	/// 게임의 정보를 출력하는(그리는)함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawGameStatus(const WorldManager* World);

	/// <summary>
	/// 플레이어의 정보를 출력하는(그리는)함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawPlayerStatus(const WorldManager* World);

	/// <summary>
	/// 플레이어의 HUD(현재는 무기)를 그려주는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawPlayerHud(const WorldManager* World);

	/// <summary>
	/// 스프라이트를 정렬하는 함수, 거리가 먼 것이 우선순위가 높게
	/// </summary>
	/// <param name="OrderVec">우선순위 벡터</param>
	/// <param name="DistVec">거리 벡터</param>
	/// <param name="Amount">스프라이트의 수</param>
	void									SortSprite(vector<int>* OrderVec, vector<double>* DistVec, int Amount);

	/// <summary>
	/// 수직으로 벽(선)을 그리는 함수
	/// </summary>
	/// <param name="Wchar">그릴 문자(whchar_t)</param>
	/// <param name="X">그릴 X좌표</param>
	/// <param name="DrawStart">세로선의 시작 좌표</param>
	/// <param name="DrawEnd">세로선의 끝 좌표</param>
	/// <param name="Attribute">글자, 배경의 색을 결정짓는 파라미터</param>
	void									DrawWallVer(wchar_t Wchar, int X, int DrawStart, int DrawEnd, const int Attribute = SCREEN_TEXT_COLOR_WHITE);

	/// <summary>
	/// 일시정지 메뉴를 그려주는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawPauseMenu(const WorldManager* World);
	/// <summary>
	/// 메인메뉴를 그려주는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawMainMenu(const WorldManager* World);

	/// <summary>
	/// GameScene의 경계를 그려주는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawBorder(const WorldManager* World);

	/// <summary>
	/// 미니맵을 그려주는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawMiniMap(const WorldManager* World);

	/// <summary>
	/// 피격 효과를 그려주는 함수(부자연 스러워 현재는 사용하지 않음)
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawOnAtackEffect(const WorldManager* World);
	
	/// <summary>
	/// 플레이어가 죽은 뒤 메뉴를 그려주는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawDeathMenu(const WorldManager* World);

	/// <summary>
	/// 게임 클리어 메뉴를 그려주는 함수
	/// </summary>
	/// <param name="World">읽기 전용 WorldManager class</param>
	void									DrawClearMenu(const WorldManager* world);
};

