#include "pch.h"
#include "WindowBump.h"
#include "Core.h"

WindowBump::~WindowBump()
{
	// 늘어난 채로 씬이 바뀌면 창을 원래대로
	if (!m_bumping)
		return;
	s_left = s_right = s_top = s_bottom = 0.f;
	Apply();
}

void WindowBump::Bump(Vector2 wallDir, float amount)
{
	if (wallDir.x < 0.f) s_left += amount;
	else if (wallDir.x > 0.f) s_right += amount;
	if (wallDir.y < 0.f) s_top += amount;
	else if (wallDir.y > 0.f) s_bottom += amount;
	s_justBumped = true;
}

void WindowBump::Update()
{
	bool idle = s_left == 0.f && s_right == 0.f && s_top == 0.f && s_bottom == 0.f;
	if (!m_bumping)
	{
		if (idle)
			return;
		// 늘어나기 직전 창 위치를 기억 (사용자가 창을 옮겨도 그 자리 기준)
		::GetWindowRect(GET_SINGLE(Core)->GetHwnd(), &m_baseRect);
		m_bumping = true;
	}

	for (float* side : { &s_left, &s_right, &s_top, &s_bottom })
		*side = std::min(*side, MAX_BUMP);

	// 새로 부딪히면 대기 시간을 다시 채운다
	if (s_justBumped)
	{
		s_justBumped = false;
		m_holdTimer = m_holdTime;
	}
	// 대기 시간 동안은 늘어난 채로 유지
	if (m_holdTimer > 0.f)
	{
		m_holdTimer -= fDT;
		Apply();
		return;
	}

	float t = std::min(m_returnSpeed * fDT, 1.f);
	for (float* side : { &s_left, &s_right, &s_top, &s_bottom })
	{
		*side = std::lerp(*side, 0.f, t);
		if (*side < 0.5f)
			*side = 0.f;
	}
	Apply();

	if (s_left == 0.f && s_right == 0.f && s_top == 0.f && s_bottom == 0.f)
		m_bumping = false;
}

void WindowBump::Apply()
{
	// SCALE 의 배수로 맞춘다 (게임 1칸 = 화면 SCALE 칸이라, 안 맞추면 그림이 1픽셀씩 어긋남)
	int l = (int)s_left / SCALE * SCALE;
	int r = (int)s_right / SCALE * SCALE;
	int t = (int)s_top / SCALE * SCALE;
	int b = (int)s_bottom / SCALE * SCALE;
	// 바뀐 게 없으면 창을 건드리지 않는다 (매 프레임 SetWindowPos 하면 화면이 하얗게 깜빡일 수 있음)
	if (l == s_applied.left && t == s_applied.top && r == s_applied.right && b == s_applied.bottom)
		return;
	s_applied = { l, t, r, b };

	int w = m_baseRect.right - m_baseRect.left;
	int h = m_baseRect.bottom - m_baseRect.top;
	::SetWindowPos(GET_SINGLE(Core)->GetHwnd(), nullptr,
		m_baseRect.left - l, m_baseRect.top - t, w + l + r, h + t + b,
		SWP_NOZORDER | SWP_NOACTIVATE);
}
