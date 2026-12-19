#include "pch.h"
#include "Tower.h"
#include "BoxCollider.h"
#include "ResourceManager.h"
#include "CameraShake.h"
#include "SoundManager.h"

Tower::Tower()
{
	SetSize({ 64, 64 });
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Tower");
	AddComponent<BoxCollider>(Vector2{ 44, 60 });
}

void Tower::Update()
{
	// 게임 오버로 시간이 멈춰도 체력바는 0 까지 내려가게 unscaled
	float t = std::min(m_hpLerpSpeed * Time::GetUnscaledDT(), 1.f);
	m_displayHp = std::lerp(m_displayHp, (float)m_hp, t);
}

void Tower::ApplyDamage(int damage)
{
	m_hp = std::max(m_hp - damage, 0);
	CameraShake::Shake(m_hitShakePower, m_hitShakeTime);
	GET_SINGLE(SoundManager)->Play("TowerHit", m_hitSoundVolume);
}

void Tower::Heal(int amount)
{
	if (IsBroken())		// 이미 부서졌으면 게임 끝
		return;
	m_hp = std::min(m_hp + amount, m_maxHp);
}

void Tower::Render(HDC hdc)
{
	Vector2 pos = GetPos();
	Vector2 size = GetSize();
	Utils::DrawTexture(hdc, m_tex, pos, size);

	// 체력바
	Vector2 barSize = { size.x, 6.f };
	Vector2 barPos = { pos.x, pos.y - size.y / 2.f - 8.f };
	float ratio = m_displayHp / (float)m_maxHp;
	Utils::FillColorRect(hdc, barPos, barSize, RGB(60, 60, 60));
	Vector2 fillSize = { barSize.x * ratio, barSize.y };
	Vector2 fillPos = { barPos.x - (barSize.x - fillSize.x) / 2.f, barPos.y };
	Utils::FillColorRect(hdc, fillPos, fillSize, RGB(0, 200, 0));

	Vector2 textPos = { pos.x, pos.y + size.y / 2.f + 8.f };
	Utils::DrawTextColorBox(hdc, textPos, { size.x, 16.f }, std::format(L"{}", (int)std::round(m_displayHp)));
}
