#pragma once
#include <set>
#include "InputManager.h"
#include "WorldManager.h"
#include "Renderer.h"

//게임을 구동하는 클래스
class GameEngine
{
private:
	static GameEngine*							Instance;

	InputManager*								SInputManager = nullptr;
	WorldManager*								SWorldManager = nullptr;
	Renderer*									SRenderer = nullptr;
	Screen*										GScreen = nullptr;
	EGameState									GameState = EGameState::BeforeGame;



	double										deltaTime = 0.0;
	bool										IsPause = false;
	bool										IsExit = false;
	bool										IsExitComplete = false;
	


												GameEngine() = default;
												~GameEngine();
public:
					

	void										Init();
	void										GameRun();
	void										LoopByState();

	/// <summary>
	/// 인스턴스 정리
	/// </summary>
	void static									ClearEngine();

	/// <summary>
	/// 새로운 Instance생성 (싱글톤)
	/// </summary>
	void static									StartEngine();
	inline static GameEngine*					GetInstance() { return Instance; }

	/// <summary>
	///  직전 프레임에서 지금 프레임까지 걸린 시간을 반환하는 함수
	/// </summary>
	/// <returns>직전 프레임에서 지금 프레임까지 걸린 시간을 반환</returns>
	inline double								GetDeltaTime() const { return deltaTime; }

	
	inline InputManager*						GetInputManager() const { return SInputManager; }
	inline WorldManager*						GetWorldManager() const { return SWorldManager; }
	inline Renderer*							GetRenderer() const { return SRenderer; }
	inline Screen*								GetScreen() { return GScreen; }

	/// <summary>
	/// 일시정지 여부를 반환하는 함수
	/// </summary>
	/// <returns>IsPause (일시정지 상태이면 true)</returns>
	inline bool									GetIsPuase() const { return IsPause; }
	inline void									SetIsPuase(bool InValue) {IsPause = InValue; }

	/// <summary>
	/// 현재 게임을 종료하는데 사용하는 IsExit의 상태를 반환하는 함수
	/// </summary>
	/// <returns>IsExit (게임 종료해야하면 true 반환)</returns>
	inline bool									GetIsExit() const { return IsExit; }
	inline void									SetIsExit(bool InValue) { IsExit = InValue; }

	/// <summary>
	/// 현재 프로그럄을 종료하는데 사용하는 IsExitComplete의 상태를 반환하는 함수
	/// </summary>
	/// <returns>IsExitComplete (프로그램 종료해야하면 true 반환)</returns>
	inline bool									GetIsExitComplete() { return IsExitComplete; }
	inline void									SetIsExitComplete(bool InValue) { IsExitComplete = InValue; }

	inline void									SetGameState(EGameState InValue) { GameState = InValue; }


};

