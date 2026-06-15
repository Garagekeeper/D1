#pragma once
#include "Define.h"

// 해당 프레임의 키 입력 상태를 저장하는 클래스
class InputManager
{
private:
	FKeyState KeyState;
public:
	void GetInput();
	void ClearInput();

	inline FKeyState GetKeyState() const { return KeyState; }
};

