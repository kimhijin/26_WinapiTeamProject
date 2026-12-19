#include "pch.h"
#include "Button.h"
#include "BoxCollider.h"
#include "SceneManager.h"
#include "Text.h"

Button::Button()
	: Button(Layer::Text, 0)
{
}

Button::Button(Layer textLayer, int textZOrder)
{
	m_text = GET_SINGLE(SceneManager)->GetCurScene()->AddObject<Text>(textLayer);
	m_text->SetZOrder(textZOrder);
	m_text->SetParentScale(Utils::MakeRect(GetPos(), GetSize()));
	m_text->SetAnchor({ Anchor::Stretch, Anchor::Stretch });
	m_text->SetRect({ 0,0,0,0 });

	m_col = AddComponent<BoxCollider>();
	m_col->SetTrigger(true);

}

void Button::Update()
{
	if (m_col->IsPointInside(Input::GetMousePos()))
	{
		if (GET_KEYDOWN(Key::LBUTTON))
		{
			// 이벤트 안에서 버튼이 꺼질 수 있으니 먼저 표시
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
	m_text->SetActive(active);

	if (!active)
		m_click = false;
}

void Button::SetText(wstring text)
{
	if (m_text == nullptr) return; m_text->SetText(text);
}

void Button::SetFontSize(int size)
{
	if (m_text == nullptr) return;
	m_text->SetFontSize(size);
}

void Button::Render(HDC hdc)
{
	//Utils::DrawRect(hdc, GetPos(), GetSize());
}

void Button::Refresh()
{
	UIElement::Refresh();
	m_text->SetParentScale(Utils::MakeRect(GetPos(), GetSize()));
}
