#pragma once
#include "UIElement.h"
class Text;
class Collider;
class Button :
    public UIElement
{
public:
    Button();
    void Update() override;
    void Render(HDC hdc) override;
private:
    void Refresh();
    void OnEnter();
    void OnExit();
public:
    void SetText(wstring text);
    void RegisterClickDown(std::function<void()> callback) { m_clickDownEvent = std::move(callback); }
    void RegisterClickUp(std::function<void()> callback) { m_clickUpEvent = std::move(callback); }
private:
    std::function<void()> m_clickDownEvent;
    std::function<void()> m_clickUpEvent;
    bool m_enter;
    Text* m_text;
    Collider* m_col;
};

