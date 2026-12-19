#include "pch.h"
#include "Panel.h"
#include "ResourceManager.h"

Panel::Panel()
{

}

void Panel::SetTexture(wstring key)
{
	// 등록 안 된 key면 nullptr이라 기본 사각형으로 그려진다
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(key);
}

void Panel::Render(HDC hdc)
{
	if (m_tex != nullptr)
		Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());
	else
		Utils::DrawRect(hdc, GetPos(), GetSize());
}
