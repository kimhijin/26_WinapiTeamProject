#include "pch.h"
#include "UIElement.h"

UIElement::UIElement()
{
	
	Refresh();
}

int UIElement::GetHorPos()
{
	// 0, 800
	int wWidth = GetParentScale().x;
	int sizeX;
	int offsetX;

	switch (m_anchorPresets.first)
	{
	case Anchor::LeftTop: //Left를 의미]
		//left는 x
		//right는 x크기
		//그래서 위치가 0이면 왼쪽에 붙어 있어야함
		sizeX = m_rect.right / 2;
		offsetX = std::lerp(sizeX, -sizeX, m_pivot.x);
		return  m_parent.left + m_rect.left + offsetX;
	case Anchor::RightBottom: //Right를 의미
		//left는 x
		//right는 x크기
		//그래서 위치가 0이면 오른쪽에 붙어 있어야함
		sizeX = m_rect.right / 2;
		offsetX = std::lerp(-sizeX, sizeX, m_pivot.x);
		return m_parent.left + wWidth - m_rect.left + offsetX;
	case Anchor::Center:
		//left는 x
		//right는 x크기
		return m_parent.left + (wWidth / 2) -m_rect.left;
	case Anchor::Stretch:
		return m_parent.left +(((wWidth - m_rect.right) - (m_rect.left)) / 2) + m_rect.left;
	}

	return 0.f;
}

int UIElement::GetVerPos()
{
	int wHeight = GetParentScale().y;
	int sizeY;
	int offsetY;

	switch (m_anchorPresets.second)
	{
	case Anchor::LeftTop: //Top를 의미
		sizeY = m_rect.bottom / 2;
		offsetY = std::lerp(-sizeY, sizeY, m_pivot.y);
		return  m_parent.top + m_rect.top + offsetY;
	case Anchor::RightBottom: //Bottom을 의미
		sizeY = m_rect.bottom / 2;
		offsetY = std::lerp(sizeY, -sizeY, m_pivot.y);
		return  m_parent.top + wHeight - m_rect.top + offsetY;
	case Anchor::Center:
		return  m_parent.top + (wHeight/2) - m_rect.top;
	case Anchor::Stretch:
		return  m_parent.top + (((wHeight - m_rect.bottom) - (m_rect.top)) / 2) + m_rect.top;
	}

	return 0.f;
}

int UIElement::GetWidth()
{
	int wWidth = GetParentScale().x;

	switch (m_anchorPresets.first)
	{
	case Anchor::LeftTop://Left를 의미
		return m_rect.right; // 위치가 다 해주기 때문에 굳이 값을 계산할 필요없음
	case Anchor::RightBottom://Right를 의미
		return m_rect.right;
	case Anchor::Center:
		return m_rect.right;
	case Anchor::Stretch:
		return (wWidth - m_rect.right) - (m_rect.left);
	}

	return 0.f;
}

int UIElement::GetHeight()
{
	int wHeight = GetParentScale().y;

	switch (m_anchorPresets.second)
	{
	case Anchor::LeftTop://Top를 의미
		return m_rect.bottom;
	case Anchor::RightBottom://Bottom을 의미
		return m_rect.bottom;
	case Anchor::Center:
		return m_rect.bottom;
	case Anchor::Stretch:
		return  (wHeight- m_rect.bottom) - (m_rect.top);
	}

	return 0.f;
}

void UIElement::Refresh()
{
	Vector2 size = { GetWidth(), GetHeight() };
	Vector2 pos = { GetHorPos(), GetVerPos() };

	SetPos(pos);
	SetSize(size);
}

