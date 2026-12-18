#pragma once
#include "UIElement.h"

// 마우스로 누르면 m_onClick 을 부르는 버튼
class Button :
    public UIElement
{
public:
    void Update() override;
    void Render(HDC hdc) override;
public:
    void SetText(const wstring& text) { m_text = text; }
    void SetOnClick(std::function<void()> fn) { m_onClick = std::move(fn); }
private:
    wstring m_text;
    std::function<void()> m_onClick;
    bool m_hover = false;
    COLORREF m_color = RGB(60, 60, 60);
    COLORREF m_hoverColor = RGB(110, 110, 110);
};
