#pragma once
#include "Transform.h"

// RayCast 진행의 공통된 요소를 모아놓은 헤더
// 현재 Ray를 쏘는게 플레이어 밖에 없어 클래스로 만들지는 않았지만, 
// 다른 Creature들도 Ray를 쏘게 되면 클래스로 만들고, 각 Creature가 자신의 Raycaster를 들도록 확장할 예정
class WorldManager;

enum class ERayCastLayer
{
	WALL,
	Creature,
};

struct FRaycasterResult
{
	bool bHit = false;
	FPos MapPos = { 0.0f, 0.0f };
	double PerpDist = 0.0;
	int Side = 0;
};

FRaycasterResult DDA(int X, ERayCastLayer TargetLayer, const WorldManager* World);

