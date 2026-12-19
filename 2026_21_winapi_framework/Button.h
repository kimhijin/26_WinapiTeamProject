#pragma once
#include "UIElement.h"
class Text;
class Collider;
class Button :
    public UIElement
{
public:
    Button();
protected:
    Button(Layer textLayer, int textZOrder);
public:
    void Update() override;
    void Render(HDC hdc) override;
    void SetActive(bool active) override;
private:
    void Refresh();
public:
    void SetText(wstring text);
    void SetFontSize(int size);
    void RegisterClickDown(std::function<void()> callback) { m_clickDownEvent = std::move(callback); }
    void RegisterClickUp(std::function<void()> callback) { m_clickUpEvent = std::move(callback); }
private:
    std::function<void()> m_clickDownEvent;
    std::function<void()> m_clickUpEvent;
    bool m_click = false;
    Text* m_text;
    Collider* m_col;
};

