#pragma once
#include <vector>
#include <list>
#include <map>
#include <unordered_map>

#include "Player.h"
#include "Enemy.h"
#include "Define.h"

struct FRaycasterResult;

// A* 알고리즘에 사용되는 구조체
struct PQNode
{
	FPos Pos = { 0, 0 };
	double Huristic = 0.0f;
	int Depth = 0;

	bool operator<(const PQNode others) const
	{
		return this->Huristic > others.Huristic;
	}

};

// 게임(인게임)의 상태를 관리하는 클래스
class WorldManager
{
private:
	// GameLoop
	FPlayer*														Player = nullptr;

																	// World의 적을 담는 벡터
	std::vector<FEnemy*>											EnemyVec;
																	
																	// 스프라이트만 지닌 개체를 담는 벡터
	std::vector<PObject*>											SpriteObjectVec;

																	// 인게임에 사용되는 격자먑
	std::vector<std::vector<int>>									WorldMap;
																	
																	// 격자에있는 Creature들을 담는 리스트
	std::vector<std::vector<std::list<Creature*>>>					CreatureMap;

																	// 지난 클리어 기록을 담는 벡터
	std::vector<std::pair<int, float>>								ClearRecordVec;

	// PauseLoop
	EPauseMenu 														PauseMenuIndex = EPauseMenu::None;
	EMainMenu 														MainMenuIndex = EMainMenu::None;
	EDeathMenu 														DeathMenuIndex = EDeathMenu::None;

																	// 애니메이션, 대기등 대기시간이 필요한 행동들을 위해 시간을 축적하는 용도로 쓰이는 변수
	double															AmountTime = 0.0;
	bool															IsClear = false;

																	// 클리어 기록을 읽거나 쓸 경로
	const std::string												ClearRecordsPath = ".\\Data\\ClearRecords.txt";

																	// 현재 획득한 열쇠의 개수
	int																KeyCount = 0;
public:
	const int														mapWidth = 24;
	const int														mapHeight = 24;

public:
																	~WorldManager();

	/// <summary>
	/// InGame을 초기화하는 함수
	/// </summary>
	void															Init();

	/// <summary>
	/// 게임 시작전의 상태를 갱신하는 함수 (스페이스 입력을 받는게 목적)
	/// </summary>
	void															UpdateBeforeGameLoop();

	/// <summary>
	/// 인게임 상태를 갱신하는 함수
	/// </summary>
	void															UpdateGameLoop();

	/// <summary>
	/// 일시정지 상태를 갱신하는 함수
	/// </summary>
	void															UpdatePauseLoop();

	/// <summary>
	/// 플레이어를 갱신하는 함수
	/// </summary>
	void															PlayerUpdate();

	/// <summary>
	/// 적들을 갱신하는 함수
	/// </summary>
	void															EnemiesUpdate();

	/// <summary>
	/// 플레이어가 죽었을때 게임의 상태를 갱신하는 함수
	/// </summary>
	void															UpdateOnPlayerDeath();

	/// <summary>
	/// 클리어 했을때 상태를 갱신하는 함수
	/// </summary>
	void															UpdateOnClear();

	/// <summary>
	/// 주어진 위치에적을 생성하는 함수
	/// </summary>
	/// <param name="EnemyPos">적을 생성할 위치를 나타내는 FPos 값</param>
	void															SpawnEnemy(FPos EnemyPos);

	/// <summary>
	/// 주어진 위치에 플레이어를 생성합니다.
	/// </summary>
	/// <param name="PlayerPos">플레이어를 생성할 위치를 나타내는 FPos 값</param>
	void															SpawnPlayer(FPos PlayerPos);

	/// <summary>
	/// 주어진 위치에 스프라이트 오브젝트를 생성합니다.
	/// </summary>
	/// <param name="PlayerPos">스프라이트 오브젝트 생성할 위치를 나타내는 FPos 값</param>
	void															SpawnSpriteObject(FPos SpritePos);

	/// <summary>
	/// 적)의 위치 변경을 지도에 반영하는 함수.
	/// </summary>
	/// <param name="Before">업데이트 이전의 위치를 나타내는 FPos 값.</param>
	/// <param name="After">업데이트 이후의 위치를 나타내는 FPos 값.</param>
	/// <param name="Target">위치 변경을 적용할 대상 적을 가리키는 포인터(FEnemy*).</param>
	void															UpdateCreatureMap(FPos Before, FPos After, FEnemy* Target);

	/// <summary>
	/// 일시정지 메뉴의 입력을 처리합니다.
	/// </summary>
	void															HandlePuaeMenu();

	/// <summary>
	/// 플레이어가 죽었을때 입력을 처리합니다.
	/// </summary>
	void															HandleDeathMenu();

	/// <summary>
	/// 메인메뉴의 입력을 처리합니다.
	/// </summary>
	void															HandleMainMenu();

	/// <summary>
	/// 클리어 메뉴의 입력을 처리합니다.
	/// </summary>
	void															HandleClear();

	/// <summary>
	/// A*를 사용하여 경로를 찾는 함수
	/// </summary>
	/// <param name="InStartPos">탐색을 시작할 FPos</param>
	/// <param name="InDestPos">탐색의 목표가될 FPos</param>
	/// <param name="InMaxDepth">탐색의 최대 깊이</param>
	/// <returns> 찾은 경로 vector<FPos>를 반환</returns>
	std::vector<FPos>												FindPath(FPos InStartPos, FPos InDestPos, int InMaxDepth);

	/// <summary>
	/// 경로를 역순으로 돌리는 함수
	/// </summary>
	/// <param name="Parent">현재 좌표의 부모를 값으로 가진 map</param>
	/// <param name="DestPos">경로의 끝 (여기서부터 역순으로 계산)</param>
	/// <returns>역순으로 정렬된 경로를 반환합니다.</returns>
	std::vector<FPos>												CalcPath(std::unordered_map<FPos,FPos>& Parent, FPos DestPos);

	/// <summary>
	/// 다음 격자로 갈 수 있는지 판단하는 함수
	/// </summary>
	/// <param name="NextPos">다음 격자의 FPos</param>
	/// <returns>갈수 있으면 true 반환</returns>
	bool															CanGo(FPos NextPos);

	/// <summary>
	/// 게임의 탈출 조건을 확인하는 함수
	/// </summary>
	/// <returns>탈출 조건 충족 여부 반환</returns>
	bool															CheckExitCondition();

	/// <summary>
	/// 클리어 기록을 파일에 쓰는 함수
	/// </summary>
	/// <param name="Score">클리어 점수</param>
	/// <param name="Time">클리어 시간</param>
	void															WriteRecord(const int Score, const std::string Time);

	/// <summary>
	/// 기록 문자열을 파싱하는 함수
	/// </summary>
	/// <param name="DataString">기록 정보들이 ','로 구분된 문자열</param>
	void															ParseRecord(std::string DataString);
	
	/// <summary>
	/// 플레이어, 적, 스프라이트 오브젝트를 생성하는 함수
	/// </summary>
	void															SpawnObject();

	/// <summary>
	/// 파일에서 클리어 기록들을 읽어오는 함수
	/// </summary>
	/// <returns></returns>
	std::string														ReadClearRecords();

	inline double													GetAmountTime() const { return AmountTime; }
	inline FPlayer*													GetPlayer() const { return Player; }
	inline FTransform*												GetPlayerTransform() const { return Player->GetTransform(); }
	inline const FPos												GetPlayerPos() const {return Player->GetTransform()->GetPos(); }

	inline const std::vector<std::vector<int>>&						GetWorldMap() const { return WorldMap; }
	inline const std::vector<std::vector<std::list<Creature*>>>&	GetCreatureMap() const { return CreatureMap; }
	inline const std::vector<FEnemy*>&								GetEnemyVec() const { return EnemyVec; }
	inline const std::vector<PObject*>&								GetSpriteObjectVec() const { return SpriteObjectVec; }

	inline const EPauseMenu											GetPauseIndex() const { return PauseMenuIndex; }
	inline void														SetPauseIndex(EPauseMenu InVal) { PauseMenuIndex = InVal; }
	inline const EMainMenu											GetMainIndex() const { return MainMenuIndex; }
	inline void														SetMainIndex(EPauseMenu InVal) { PauseMenuIndex = InVal; }
	inline bool														GetIsPlayerDead() const { return Player->GetState() == ECreatureState::Dead; }
	inline bool														GetIsClear() const { return IsClear; }
	inline const std::vector<std::pair<int, float>>&				GetClearRecord() const { return ClearRecordVec; }
	inline const int												GetKeyCount() const { return KeyCount; }
};

