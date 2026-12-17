#include "pch.h"
#include "Text.h"

void Text::Update()
{
}

void Text::Render(HDC hdc)
{
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, RGB(25, 25, 25));

}
