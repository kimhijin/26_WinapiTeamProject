#include "pch.h"
#include "Input.h"
#include "Core.h"
#include "Window.h"
#include "WindowBump.h"
void Input::Update()
{
	HWND hWnd = GET_SINGLE(Core)->GetHwnd();
	bool isFocus = (::GetFocus() == hWnd);
	for (int vk = 1; vk < KEY_COUNT; ++vk)
	{
						// 0000 8000 8001 0001
		bool pressNow = isFocus && (::GetAsyncKeyState(vk) & 0x8000) != 0;
		KeyState& state = m_keys[vk];
		bool pressPrev = (state == KeyState::DOWN ||
			       			state == KeyState::PRESS);
		if (pressNow)
			state = pressPrev ? KeyState::PRESS : KeyState::DOWN;
		else
			state = pressPrev ? KeyState::UP : KeyState::NONE;
	}

	POINT pt = {};
	::GetCursorPos(&pt);
	::ScreenToClient(hWnd, &pt);
	// 창 왼쪽/위가 늘어나면 창 안의 (0,0) 도 같이 밀리니까 그만큼 빼서 게임 좌표로
	const RECT& bump = WindowBump::GetBump();
	m_mousePos = Vector2(pt.x - bump.left, pt.y - bump.top) / SCALE;

	// 휠
	m_wheel = Window::ConsumeWheel() / WHEEL_DELTA;
}


