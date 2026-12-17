#include "pch.h"
#include "CameraShake.h"

void CameraShake::Shake(float power, float time)
{
	// 지금 흔들림보다 약하면 무시 (센 흔들림이 약한 걸로 덮이지 않게)
	float curPower = s_timer > 0.f ? s_power * (s_timer / s_time) : 0.f;
	if (power < curPower)
		return;
	s_power = power;
	s_time = time;
	s_timer = time;
}

void CameraShake::Update()
{
	if (s_timer <= 0.f)
	{
		m_offset = {};
		return;
	}
	s_timer -= fDT;
	float power = s_power * std::max(s_timer / s_time, 0.f);
	m_offset.x = ((float)rand() / RAND_MAX * 2.f - 1.f) * power;
	m_offset.y = ((float)rand() / RAND_MAX * 2.f - 1.f) * power;
}

void CameraShake::Render(HDC hdc)
{
	// 그리는 기준점을 흔들림만큼 옮긴다. Core 가 씬을 다 그린 뒤 원래대로 돌려놓음
	::OffsetViewportOrgEx(hdc, (int)m_offset.x, (int)m_offset.y, nullptr);
}
