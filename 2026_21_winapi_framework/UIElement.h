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
	void SetAnchor(std::pair<Anchor, Anchor> anchorPresets) 
	{ m_anchorPresets = anchorPresets; }
	const std::pair<Anchor, Anchor> GetAnchorPresets() const { return m_anchorPresets; }
	//Anchor모드가 Middle로 바뀌었다면 left, top은 위치 right, bottom은 크기가됨
	void SetRect(RECT rect) { m_rect = rect;  Refresh(); }
	const RECT GetRect() const { return m_rect; }
	//0~1 사이값으로 설정하는걸 추천
	void SetPivot(Vector2 pivot) { m_pivot = pivot; Refresh();}
	//0~1 사이값으로 설정하는걸 추천
	void SetScaleFactor(float factor) { m_scaleFactor = factor; }
private:
	Vector2 GetWindowScale() { return { WINDOW_WIDTH / m_scaleFactor, WINDOW_HEIGHT / m_scaleFactor }; }
	int GetHorPos();
	int GetVerPos();
	int GetWidth();
	int GetHeight();
	void Refresh();
private:
	std::pair<Anchor, Anchor> m_anchorPresets;
	RECT m_rect;
	Vector2 m_pivot = { 0.5f,0.5f };
	float m_scaleFactor = 1;
};

