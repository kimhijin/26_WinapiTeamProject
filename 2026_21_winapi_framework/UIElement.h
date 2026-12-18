#pragma once
#include "Object.h"
enum class Anchor : BYTE
{
	LeftTop, //Left랑 Top을 동시에 의미한다는 뜻
	RightBottom, // Right가 될수도 있고 Bottom이 될수도 있습니다
	Center,
	Stretch
};
class UIElement : public Object
{
public:
	UIElement();
public:
	//첫번째 인수가 가로 두번째 인수가 세로
	void SetAnchor(std::pair<Anchor, Anchor> anchorPresets)
	{
		m_anchorPresets = anchorPresets;
	}
	const std::pair<Anchor, Anchor> GetAnchorPresets() const { return m_anchorPresets; }
	//Anchor모드가 Middle로 바뀌었다면 left, top은 위치 right, bottom은 크기가됨
	void SetRect(RECT rect) { m_rect = rect;  Refresh(); }
	const RECT GetRect() const { return m_rect; }
	//0~1 사이값으로 설정하는걸 추천
	void SetPivot(Vector2 pivot) { m_pivot = pivot; Refresh(); }
	//0~1 사이값으로 설정하는걸 추천
	void SetParentScale(RECT parent) { m_parent = parent; Refresh(); }
protected:
	Vector2 GetParentScale() { return { (m_parent.right - m_parent.left) , (m_parent.bottom - m_parent.top) }; }
	int GetHorPos();
	int GetVerPos();
	int GetWidth();
	int GetHeight();
	virtual void Refresh();
protected:
	std::pair<Anchor, Anchor> m_anchorPresets = { Anchor::Stretch, Anchor::Stretch };
	RECT m_rect{ 0,0,0,0 };
	RECT m_parent = {0, 0,WINDOW_WIDTH, WINDOW_HEIGHT };
	Vector2 m_pivot = { 0.5f,0.5f };
};

