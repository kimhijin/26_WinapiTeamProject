#include "pch.h"
#include "SoundSlider.h"
#include "SceneManager.h"
#include "SettingButton.h"
#include "Panel.h"

// 로프에 매달린 플레이어 모양의 손잡이
class SliderHandle : public SettingButton
{
public:
	void Render(HDC hdc) override { Utils::DrawEllipse(hdc, GetPos(), GetSize()); }
};

SoundSlider::SoundSlider()
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();

	m_line = scene->AddObject<Panel>(Layer::Setting);
	m_line->SetAnchor({ Anchor::Center, Anchor::LeftTop });
	m_line->SetPivot({ 0.5f, 1.f });
	m_line->SetZOrder(SettingZ::Line);
	m_handle = scene->AddObject<SliderHandle>(Layer::Setting);
	m_handle->SetZOrder(SettingZ::Handle);
	m_handle->SetAnchor({ Anchor::Center, Anchor::LeftTop });
	m_handle->SetPivot({ 0.5f, 1.f });
	m_handle->RegisterClickDown([this]() {HandleClickDown(); });
	m_handle->RegisterClickUp([this]() {HandleClickUp(); });
}

void SoundSlider::Update()
{
	if (!m_dragging)
		return;

	Vector2 mousePos = Input::GetMousePos();
	SetValueFromMouse(mousePos.y);
}

void SoundSlider::Render(HDC hdc)
{
	float x = GetPos().x;
	float w = GetSize().x;
	float top = GetTop();
	float bottom = top + GetSize().y;

	// 위 20: 이름 + 천장 상자
	Utils::DrawTextColorBox(hdc, { x, top + TEXT_HEIGHT / 2 }, { w, TEXT_HEIGHT }, m_label);
	Utils::DrawRect(hdc, { x, top + TOP_SPACE - BOX_HEIGHT / 2 }, { BOX_WIDTH, BOX_HEIGHT });

	// 아래 20: 바닥 상자 + 숫자
	Utils::DrawRect(hdc, { x, bottom - BOTTOM_SPACE + BOX_HEIGHT / 2 }, { BOX_WIDTH, BOX_HEIGHT });
	Utils::DrawTextColorBox(hdc, { x, bottom - TEXT_HEIGHT / 2 }, { w, TEXT_HEIGHT }, std::to_wstring(m_value));
}

void SoundSlider::Refresh()
{
	UIElement::Refresh();

	UpdateHandle();
}

void SoundSlider::SetActive(bool active)
{
	UIElement::SetActive(active);
	m_line->SetActive(active);
	m_handle->SetActive(active);

	if (!active)
		m_dragging = false;
}

void SoundSlider::SetValue(int value)
{
	m_value = std::clamp(value, 0, 100);
	UpdateHandle();
}

void SoundSlider::UpdateHandle()
{
	// 0이면 천장 바로 아래, 100이면 바닥 바로 위
	int y = (int)std::lerp(0.f,GetTravel(), m_value / 100.f);
	RECT parent = Utils::MakeRect(GetPos(), GetSize());

	m_handle->SetParentScale(parent);
	m_handle->SetRect({ 0, TOP_SPACE + y, HANDLE_SIZE, HANDLE_SIZE });

	m_line->SetParentScale(parent);
	m_line->SetRect({ 0, TOP_SPACE, LINE_WIDTH, y });
}


void SoundSlider::SetValueFromMouse(float mouseY)
{
	float travel = GetTravel();
	if (travel <= 0.f)
		return;

	// 손잡이 중심이 마우스를 따라가게
	float y = mouseY - (GetTop() + TOP_SPACE + HANDLE_SIZE / 2);
	int value = std::clamp((int)std::round(y / travel * 100.f), 0, 100);
	if (value == m_value)
		return;

	SetValue(value);
	if (m_changeEvent)
		m_changeEvent(m_value);
}

void SoundSlider::HandleClickDown()
{
	if (m_lock)
		return;
	m_dragging = true;
}

void SoundSlider::HandleClickUp()
{
	m_dragging = false;
}
