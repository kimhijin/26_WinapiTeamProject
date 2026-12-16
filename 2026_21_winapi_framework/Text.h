#pragma once
#include "UIElement.h"
class Text :
    public UIElement
{
public:
    void Update() override;
    void Render(HDC hdc) override;
public:
    void SetText(wstring text) { m_text = text; }
    wstring GetText() { return m_text; }
private:
    wstring m_text;
};

