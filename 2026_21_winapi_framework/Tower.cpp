#include "pch.h"
#include "Tower.h"
#include "BoxCollider.h"
#include "ResourceManager.h"

Tower::Tower()
{
	SetSize({ 64, 64 });
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Tower");
	AddComponent<BoxCollider>(Vector2{ 44, 60 });
}

void Tower::TakeDamage(int damage)
{
	m_hp = std::max(m_hp - damage, 0);
}

void Tower::Render(HDC hdc)
{
	Vector2 pos = GetPos();
	Vector2 size = GetSize();
	Utils::DrawTexture(hdc, m_tex, pos, size);

	// Ã¼·Â¹Ù
	Vector2 barSize = { size.x, 6.f };
	Vector2 barPos = { pos.x, pos.y - size.y / 2.f - 8.f };
	float ratio = (float)m_hp / (float)m_maxHp;
	Utils::DrawAlpha(hdc, barPos, barSize, RGB(60, 60, 60), 255);
	Vector2 fillSize = { barSize.x * ratio, barSize.y };
	Vector2 fillPos = { barPos.x - (barSize.x - fillSize.x) / 2.f, barPos.y };
	Utils::DrawAlpha(hdc, fillPos, fillSize, RGB(0, 200, 0), 255);

	Vector2 textPos = { pos.x, pos.y + size.y / 2.f + 8.f };
	Utils::DrawTextColorBox(hdc, textPos, { size.x, 16.f }, std::format(L"{}", m_hp));
}
