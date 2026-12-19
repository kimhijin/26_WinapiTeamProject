#include "pch.h"
#include "Text.h"

Text::~Text()
{
	if (m_font != nullptr)
		::DeleteObject(m_font);
}
void Text::SetFontSize(int size)
{
	if (m_font != nullptr)
		::DeleteObject(m_font);   

	m_font = ::CreateFont(size, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Arial");
}

void Text::Render(HDC hdc)
{
	HFONT oldFont = nullptr;
	if (m_font != nullptr)
		oldFont = (HFONT)::SelectObject(hdc, m_font);

	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, RGB(25, 25, 25));

	if (oldFont != nullptr)
		::SelectObject(hdc, oldFont);
}

