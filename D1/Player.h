#pragma once
#include "Creature.h"

class WorldManager;

// 플레이어의 상태를 관리하는 클래스
class FPlayer : public Creature
{
private:
	const int		BulletMax = 6;
	int				CurrentBullet = BulletMax;
	double			BlinkDurationMax = 0.2;
	double			CurrenBlinkDuration = BlinkDurationMax;
public:
								//constructor
					FPlayer(FCreatureBaseStat _Stat, FTransform _Transform, FSprite _Sprites)
						: Creature(_Stat, _Transform, _Sprites) {}
					FPlayer(FTransform _Transform, FSprite _Sprites)
						: Creature({ 100,100,100 }, _Transform, _Sprites) {}

	/// <summary>
	/// 플레이어를 갱신하는 함수
	/// </summary>
	/// <param name="World">갱신에 사용될 읽기 전용 WorldManager클래스</param>
	void			Update(const WorldManager* World);

	/// <summary>
	/// 플레이어를 회전 시키는 함수
	/// </summary>
	void			Roate();

	/// <summary>
	/// 플레이어를 이동시키는함수
	/// </summary>
	/// <param name="World">계산에 사용될 읽기 전용 WorldManager클래스</param>
	void			Move(const WorldManager* World);

	/// <summary>
	/// 플레이어의 FSM을 관리하는 함수
	/// </summary>
	void			UpdateState();

	/// <summary>
	/// FSM에 따른 행동을 결정하는 함수
	/// </summary>
	/// <param name="World">계산에 사용될 읽기 전용 WorldManager클래스</param>
	/// 
	void			UpdateStateBehavior(const WorldManager* World);

	/// <summary>
	/// 기본 클래스의 Attack 함수를 재정의하여 지정된 Creature 대상에게 공격을 수행.
	/// </summary>
	/// <param name="Target">공격할 대상인 Creature 객체의 포인터.</param>
	virtual void	Attack(Creature* Target) override;

	inline bool		GetbBlink() const { return bBlink; }
	inline int		GetBullet() { return CurrentBullet; }
	inline int		GetMaxBullet() { return BulletMax; }

};