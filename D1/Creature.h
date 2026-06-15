#pragma once

#include "Define.h"
#include "PObject.h"
#include "Sprite.h"

// 생물체가 가질 기본 스탯을 모은 구조체
struct FCreatureBaseStat
{
	int						AttackDamage	= 10;
	int						Hp				= 100;
	int						MaxHp			= 100;
};

// 생물체의 상태를 모은 열거형
// State변경시 반드시 SetState를 사용할 것
// State확인시 반드시 GetState를 사용할 것
enum class ECreatureState
{
	Idle = 0,
	Attack,
	OnAttacked,
	Dead,
	OnDead,
	Patrol,
	MoveToTarget,
	ECreatureStateLen,
};

// 현재 생물체가 그릴 스프라이트의 인덱스를 위한 열거형
enum class ECreatureSpriteIndex
{
	Idle = 0,
	AttackStart = 1,
	AttackEnd,
	Dead,
	OnAttacked,
};

class Creature : public PObject
{

protected:
	// Stat
	FCreatureBaseStat		Stat;
	ECreatureState			State;
	ECreatureState			PrevState = ECreatureState::Idle;
							
							// 현재 플레이어의 시야각에 있는지여부
	bool					IsInSight = false;
							// 지금 깜빡여야하는지 표시하는 bool 변수
	bool					bBlink = false;
	std::string				Name = "Creature";

public:
	//constructor
							Creature() = default;
							Creature(FCreatureBaseStat _Stat, FTransform _TransForm, FSprite _Sprites)
								: Stat(_Stat), PObject(_TransForm, _Sprites), State(ECreatureState::Idle){ }
	virtual					~Creature();

	//stat
	inline int				GetHp() { return Stat.Hp; };
	inline int				GetmaxHp(){	return Stat.MaxHp;	}
	int						GetAttackDamage();
	void					SetAttackDamage();

	/// <summary>
	/// Target에게 공격하는 함수
	/// </summary>
	/// <param name="Target">공격의 대상이 되는 Creature의 포인터</param>
	virtual void			Attack(Creature* Target);

	/// <summary>
	/// Damage를 받는 함수
	/// </summary>
	/// <param name="Amount">받을 데미지 총량</param>
	/// <param name="From">나에게 피해를 준 Creature포인터</param>
	virtual void			GetDamage(int Amount, Creature* From);
	
	/// <summary>
	/// 체력을 회복하는 함수
	/// </summary>
	/// <param name="Amount">회복 총량</param>
	virtual void			GetHeal(int Amount);

	/// <summary>
	/// 공격을 받았을 때 호출되는 함수
	/// </summary>
	/// <param name="From">나를 공격한 Creature의 포인터</param>
	virtual void			OnAttacked(Creature* From);

	/// <summary>
	///  죽었을 때 호출되는 함수
	/// </summary>
	virtual void			OnDead();

	inline ECreatureState	GetState() const { return State; }
	inline void				SetState(ECreatureState _State) { State = _State; AmountTime = 0.0; }

	inline bool				GetIsInSight() const { return IsInSight; }
	inline void				SetIsInSight(bool InValue) { IsInSight = InValue; }
	inline std::string		GetName() { return Name; }

};