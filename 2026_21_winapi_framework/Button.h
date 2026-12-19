#pragma once
#include "UIElement.h"
class Collider;
class Texture;
class Button :
    public UIElement
{
public:
    Button();
    ~Button() override;
public:
    void Update() override;
    void Render(HDC hdc) override;
    void SetActive(bool active) override;
public:
    void SetTexture(wstring key);
    void SetText(wstring text) { m_text = std::move(text); }
    void SetFontSize(int size);
    void RegisterClickDown(std::function<void()> callback) { m_clickDownEvent = std::move(callback); }
    void RegisterClickUp(std::function<void()> callback) { m_clickUpEvent = std::move(callback); }
private:
    std::function<void()> m_clickDownEvent;
    std::function<void()> m_clickUpEvent;
    bool m_click = false;
    wstring m_text;
    HFONT m_font = nullptr;
    Collider* m_col;
    Texture* m_tex = nullptr;
};

