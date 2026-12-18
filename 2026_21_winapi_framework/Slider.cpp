#include "pch.h"
#include "Slider.h"
#include "SceneManager.h"
#include "Button.h"
SoundSlider::SoundSlider()
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	m_handle = scene->AddObject<Button>(Layer::UI);
	m_handle->SetAnchor({ Anchor::Center, Anchor::LeftTop });
	m_handle->RegisterClickDown([this]() {HandleClickDown(); });
	m_handle->RegisterClickUp([this]() {HandleClickUp(); });

}
void SoundSlider::Update()
{
	if (m_dragging)
	{
		Vector2 mousePos = Input::GetMousePos();

		//float y = std::clamp(mousePos.y, 0, )
	}
}

void SoundSlider::Render(HDC hdc)
{
	//위에 박스 그리고
	//아래 박스 그리고

}

void SoundSlider::Refresh()
{
	UIElement::Refresh();

	m_handle->SetParentScale(Utils::MakeRect(GetPos(), GetSize()));
	m_handle->SetAnchor({ Anchor::Stretch, Anchor::LeftTop });
	m_handle->SetRect({ 0, 20 + m_value, 0,(long)GetSize().x });
}

void SoundSlider::SetValue(int value)
{

}

void SoundSlider::UpdateHandle()
{
	// 현재 value값에 맞춰 위치 조정
	float  y = std::lerp(0, GetSize().y - 40, m_value);
}

void SoundSlider::HandleClickDown()
{
	m_dragging = true;
}

void SoundSlider::HandleClickUp()
{
	m_dragging = false;
}
