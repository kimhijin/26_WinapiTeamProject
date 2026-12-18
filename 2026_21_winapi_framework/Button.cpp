#include "pch.h"
#include "Button.h"
#include "BoxCollider.h"
#include "SceneManager.h"
#include "Text.h"

Button::Button()
{
	m_text = GET_SINGLE(SceneManager)->GetCurScene()->AddObject<Text>(Layer::Text);
	m_text->SetParentScale(Utils::MakeRect(GetPos(), GetSize()));
	m_text->SetAnchor({ Anchor::Stretch, Anchor::Stretch });
	m_text->SetRect({ 0,0,0,0 });

	m_col = AddComponent<BoxCollider>();
	m_col->SetTrigger(true);
	SetScaleFactor(1.f);

}

void Button::Update()
{
	if (m_col->IsPointInside(Input::GetMousePos()))
	{
		if (!m_enter)
		{
			OnEnter();
			m_enter = true;
		}

		if (GET_KEYDOWN(Key::LBUTTON)&& m_clickEvent)
			m_clickEvent();

	}
	else if (m_enter)
	{
		OnExit();
		m_enter = false;
	}
}

void Button::SetText(wstring text)
{
	if (m_text == nullptr) return; m_text->SetText(text);
}

void Button::Render(HDC hdc)
{
	Utils::DrawRect(hdc, GetPos(), GetSize());
}

void Button::Refresh()
{
	UIElement::Refresh();
	m_text->SetParentScale(Utils::MakeRect(GetPos(), GetSize()));
}

void Button::OnEnter()
{
	if (m_enterEvent)
		m_enterEvent();
}

void Button::OnExit()
{
	if (m_exitEvent)
		m_exitEvent();
}
