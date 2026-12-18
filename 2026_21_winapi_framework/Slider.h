#pragma once
#include "UIElement.h"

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
	void SetLabel(const wstring& label) { m_label = label; }
	void SetValue(int value);
	int GetValue() const { return m_value; }
	void RegisterChange(std::function<void(int)> callback) { m_changeEvent = std::move(callback); }
private:
	void UpdateHandle();
	float GetTopY();
	float GetBottonY();
	void HandleClickDown();
	void HandleClickUp();
private:
	wstring m_label;
	int m_value = 100;
	bool m_dragging = false;
	std::function<void(int)> m_changeEvent;
	Button* m_handle;
};

