#pragma once
#include "UIElement.h"
class Text :
    public UIElement
{
public:
    ~Text();
public:
    void Render(HDC hdc) override;
public:
    void SetFontSize(int size);
    void SetText(wstring text) { m_text = text; }
    wstring GetText() { return m_text; }
private:
    HFONT m_font = nullptr;
    wstring m_text;
};

