#pragma once
#include "Transform.h"
#include "Sprite.h"


class PObject
{
protected:

	// Pos and Vector
	FTransform					Transform;
	FSprite						Sprites;

	double						AmountTime = 0.0;
	int							Score = 0;


public:
								PObject() = default;
								PObject(FTransform _Transform, FSprite _Sprites) : Transform(_Transform), Sprites(_Sprites) {}
	virtual						~PObject();

	// Pos and Vector
	inline double				GetTheta() const { return Transform.Theta; }
	inline FSprite*				GetSprite() { return &Sprites; }
	inline FTransform*			GetTransform() { return &Transform; }


	/// <summary>
	/// 다음 FPos로 이동하는 함수
	/// </summary>
	/// <param name="NextPos">이동할 FPos</param>
	virtual void				MoveTo(FPos NextPos);

	/// <summary>
	/// 다음 Fvec으로 회전하는 함수
	/// </summary>
	/// <param name="NextVec">목표 FVec </param>
	/// <param name="_Theta">회전한 각도</param>
	void						RotateTo(FVec NextVec, double _Theta);

	/// <summary>
	/// 점수를 반환하는 함수
	/// </summary>
	/// <returns>현재 오브젝트의 점수를 반환</returns>
	inline int					GetScore() { return Score; }
	inline void					AddScore(int Amount) { Score += Amount; }

};

