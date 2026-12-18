#include "pch.h"
#include "Button.h"

void Button::Update()
{
	Vector2 mouse = Input::GetMousePos();
	Vector2 half = GetSize() / 2.f;
	Vector2 pos = GetPos();
	m_hover = mouse.x >= pos.x - half.x && mouse.x <= pos.x + half.x
		&& mouse.y >= pos.y - half.y && mouse.y <= pos.y + half.y;

	if (m_hover && GET_KEYDOWN(Key::LBUTTON) && m_onClick)
		m_onClick();
}

void Button::Render(HDC hdc)
{
	Utils::FillColorRect(hdc, GetPos(), GetSize(), m_hover ? m_hoverColor : m_color);
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, RGB(255, 255, 255));
}
