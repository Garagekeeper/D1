#pragma once
#include "Creature.h"
#include "vector"
#include "list"

class WorldManager;

// 적의 상태를 관리하는 클래스
class FEnemy : public Creature
{

private:
									// Idle에서 patrol로 넘어갈 확률
	const float						EnemyPatrolPerCentage = 0.3f;
									// Patrol에서 Idle로 넘어갈 확률
	const float						EnemyIdlePerCentage = 0.5f;
									// 적의 공격 딜레이(초)
	const float						AttackDelayMax = 1.0f;
									// 깜빡임 지속시간
	double							BlinkDurationMax = 0.5;
									// 적이 나를 죽였을 때 받는 점수
	int								RewardScore = 50;
									//경로 탐색시 최대 깊이
	int								FindDepth = 10;
	float							PatrolPercentage = EnemyPatrolPerCentage;
									// 적이 플레이어를 탐지하는 최소거리
	double							DetectRadius = 5.0;
									// 공격범위
	double							AttackRange = 1.1;
	double							CurrentAttackDelay = AttackDelayMax;
	bool							bCanAttack = true;
									// 데미지를 한번만 적용하기위해 사용된느 Bool
	bool							bApplyDamege = false;
	double							CurrenBlinkDuration = BlinkDurationMax;
	ECreatureSpriteIndex			SpriteIndex = ECreatureSpriteIndex::Idle;

public:

									FEnemy(FCreatureBaseStat _Stat, FTransform _Transform, FSprite _Sprites)
										: Creature(_Stat, _Transform, _Sprites)
									{}
									FEnemy(FTransform _Transform, FSprite _Sprites)
										: Creature({ 10,500,500 }, _Transform, _Sprites)
									{}

	/// <summary>
	/// Enemy이동 및 ClreatyreMap update
	/// </summary>
	/// <param name="NextPos">이동할 FPos</param>
	/// <param name="World">ClreatyreMap update를 위한 World class포인터</param>
	void							MoveToWithArray(FPos NextPos, WorldManager* World);

	/// <summary>
	/// Enemy의 상태를 갱신하는 함수
	/// </summary>
	/// <param name="World">갱신을 위한 World class포인터</param>
	void							Update(WorldManager* World);

	/// <summary>
	/// Enemy의 방향벡터를 결정하는(회전하는)함수
	/// </summary>
	void							Rotate();

	/// <summary>
	/// Eenemy를 움직이는 함수(다음으로 이동할 좌표를 계산하는 함수)
	/// </summary>
	/// <param name="World">계산을 위한 World class포인터</param>
	void							Move(WorldManager* World);

	/// <summary>
	/// FSM을 관리하기 위한 함수
	/// </summary>
	/// <param name="World">갱신을 위한 World class포인터</param>
	void							UpdateState(WorldManager* World);

	/// <summary>
	/// 플레이어가 감지범위 안에 있는지 확인하는 함수
	/// </summary>
	/// <param name="World">계산을 위해 사용되는  World class포인터</param>
	/// <returns></returns>
	bool							CheckPlayerInDetectRange(WorldManager* World);

	/// <summary>
	/// 플레이어가 공굑범위 안에 있는지 확인하는 함수
	/// </summary>
	/// <param name="World">계산을 위해 사용되는  World class포인터</param>
	/// <returns></returns>
	bool							CheckPlayerInAttackRange(WorldManager* World);

	/// <summary>
	/// 데미지를 받는 함수
	/// </summary>
	/// <param name="Amount">데미지 총량</param>
	/// <param name="From">이 객체에 데미지를 입힌 Creature의 포인터</param>
	virtual void					GetDamage(int Amount, Creature* From) override;

	inline ECreatureSpriteIndex		GetSpriteIndex() const { return SpriteIndex; }
	inline bool						GetbBlink() const { return bBlink; }
	inline void						SetSpriteIndex(ECreatureSpriteIndex InValue) { SpriteIndex = InValue; }
};

