#pragma once
#include "UIElement.h"

class Panel;
class Button;
class SoundSlider :
    public UIElement
{
public:
	SoundSlider();
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void Refresh() override;
	void SetActive(bool active) override;
	void SetLabel(const wstring& label) { m_label = label; }
	void SetValue(int value);
	int GetValue() const { return m_value; }
	void SetLock(bool lock) { m_lock = lock; }	// 키 입력 대기 중에는 움직이지 않게
	void RegisterChange(std::function<void(int)> callback) { m_changeEvent = std::move(callback); }
private:
	void UpdateHandle();
	void HandleClickDown();
	void HandleClickUp();
	bool IsInsideTrack(Vector2 point);
	void SetValueFromMouse(float mouseY);
	float GetTop() const { return GetPos().y - GetSize().y / 2; }
	float GetTravel() const { return GetSize().y - TOP_SPACE - BOTTOM_SPACE - HANDLE_SIZE; }	// 손잡이가 움직이는 거리
private:
	static constexpr int TOP_SPACE = 20;	// 이름 + 천장 상자
	static constexpr int BOTTOM_SPACE = 20;	// 바닥 상자 + 숫자
	static constexpr int TEXT_HEIGHT = 16;
	static constexpr int BOX_WIDTH = 34;
	static constexpr int BOX_HEIGHT = 4;
	static constexpr int HANDLE_SIZE = 18;
	static constexpr int LINE_WIDTH = 2;
	wstring m_label;
	int m_value = 100;
	bool m_dragging = false;
	bool m_lock = false;
	std::function<void(int)> m_changeEvent;
	Button* m_handle;
	Panel* m_line;
};

