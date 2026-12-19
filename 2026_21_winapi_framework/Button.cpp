#include "pch.h"
#include "Button.h"
#include "BoxCollider.h"
#include "SoundManager.h"
#include "ResourceManager.h"

Button::Button()
{
	m_col = AddComponent<BoxCollider>();
	m_col->SetTrigger(true);
}

Button::~Button()
{
	if (m_font != nullptr)
		::DeleteObject(m_font);
}

void Button::Update()
{
	if (m_col->IsPointInside(Input::GetMousePos()))
	{
		if (GET_KEYDOWN(Key::LBUTTON))
		{
			// 이벤트 안에서 버튼이 꺼질 수 있으니 먼저 표시
			GET_SINGLE(SoundManager)->Play("Click", 1);
			m_click = true;
			if (m_clickDownEvent)
				m_clickDownEvent();
		}
	}
	if (GET_KEYUP(Key::LBUTTON) && m_click)
	{
		m_click = false;
		if (m_clickUpEvent)
			m_clickUpEvent();
	}
}

void Button::SetActive(bool active)
{
	UIElement::SetActive(active);

	if (!active)
		m_click = false;
}

void Button::SetTexture(wstring key)
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(key);
}

void Button::SetFontSize(int size)
{
	if (m_font != nullptr)
		::DeleteObject(m_font);

	m_font = ::CreateFont(size, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Arial");
}

void Button::Render(HDC hdc)
{
	if (m_tex != nullptr)
		Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());
	else
		Utils::DrawRect(hdc, GetPos(), GetSize());

	HFONT oldFont = nullptr;
	if (m_font != nullptr)
		oldFont = (HFONT)::SelectObject(hdc, m_font);

	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), m_text, RGB(25, 25, 25));

	if (oldFont != nullptr)
		::SelectObject(hdc, oldFont);
}
