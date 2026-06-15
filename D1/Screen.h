#pragma once

#include <iostream>
#include <vector>
#include "Define.h"

using namespace std;

// 스크린 버퍼들을 관리하는 함수
class Screen
{
public : 
	// 더블 버퍼링에 사용할 스크린 버퍼
	HANDLE ScreenBuffer[2];
	// 현재 쓰기중인 버퍼의 인덱스
	int CurrentScreenBufferIndex;
	// 버퍼의 크기를 가져오기위한 info
	CONSOLE_SCREEN_BUFFER_INFO BufferInfo;
	int TotalHorSize;
	int TotalVerSize;
	int SceneHorSize;
	int SceneVerSize;
	CHAR_INFO* CharInfoBuffer;
	vector<double> Zbuffer;

public:
	// 화면 클래스 생성자
	Screen() :
		ScreenBuffer{ nullptr, nullptr },
		CurrentScreenBufferIndex(0),
		BufferInfo{},
		TotalHorSize(0),
		TotalVerSize(0),
		SceneHorSize(0),
		SceneVerSize(0),
		CharInfoBuffer(nullptr)
	{}

	virtual ~Screen();

	/// <summary>
	/// 초기화 함수, 버퍼를 생성하고, info를 가져옴
	/// </summary>
	/// <returns>성공 여부를 반환한다</returns>
	bool Init();

	/// <summary>
	/// 버퍼에 스트링을 출력하는 함수
	/// </summary>
	/// <param name="str">출력할 스트링</param>
	/// <param name="position">출력할 좌표</param>
	void PrintString(const wstring& str, const int x, const int y, const int Attributes = SCREEN_TEXT_COLOR_WHITE);

	/// <summary>
	/// CHAR_INFO 버퍼에 문자를 출력하는 함수
	/// 스크린버퍼에 바로 뿌리는 것이 아님.
	/// </summary>
	/// <param name="ch">출력할 문자</param>
	/// <param name="X">출력할 X 위치</param>
	/// <param name="Y">출력할 Y 위치</param>
	/// <param name="Attributes">해당 문자의 어트리뷰트 (컬러) 7 = WHITE</param>
	void PrintChar(const wchar_t ch, const int X, const int Y, const int Attributes = SCREEN_TEXT_COLOR_WHITE);

	/// <summary>
	/// 지정한 위치에서 주어진 길이만큼 문자를 가로로 출력.
	/// </summary>
	/// <param name="ch">출력할 wchar_t 문자.</param>
	/// <param name="x">출력을 시작할 수평 좌표(열).</param>
	/// <param name="y">출력을 시작할 수직 좌표(행).</param>
	/// <param name="length">출력할 문자 수(길이).</param>
	/// <param name="Attributes">출력 속성(예: 콘솔 색상이나 속성 비트)을 나타내는 정수.</param>
	void PrintHor(const wchar_t ch, const int x, const int y, const int length, const int Attributes);

	/// <summary>
	/// 지정한 위치에서 주어진 길이만큼 문자를 세로로 출력.
	/// </summary>
	/// <param name="ch">출력할 wchar_t 문자.</param>
	/// <param name="x">출력을 시작할 수평 좌표(열).</param>
	/// <param name="y">출력을 시작할 수직 좌표(행).</param>
	/// <param name="length">출력할 문자 수(길이).</param>
	/// <param name="Attributes">출력 속성(예: 콘솔 색상이나 속성 비트)을 나타내는 정수.</param>
	void PrintVer(const wchar_t ch, const int x, const int y, const int length, const int Attributes);

	/// <summary>
	/// 버퍼를 교환하는 함수
	/// CHAR_INFO 버퍼를 스크린 버퍼에 출력하고 스크린 버퍼를 교환
	/// </summary>
	/// <returns>성공 여부를 반환한다.</returns>
	bool ChangeScreenBuffer();

	/// <summary>
	/// 화면을 비우는 함수.
	/// 버퍼를 교체할 때 호출된다.
	/// </summary>
	void ClearScreen();
};
