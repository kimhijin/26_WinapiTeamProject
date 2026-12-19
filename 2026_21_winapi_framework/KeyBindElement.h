#pragma once
#include "UIElement.h"
class Button;
class Text;
class KeyBindElement :
    public UIElement
{
public:
    KeyBindElement();
    void Init(Action action, Key key);
    void Refresh() override;
    void SetActive(bool active) override;
    void SetKey(Key key);
    void SetSelect(bool select);    
    void RegisterClick(std::function<void()> callback);
    Action GetAction() const { return m_action; }
private:
    wstring GetActionStr(Action action);
    wstring GetKeyStr(Key key);
private:
    Text* m_title;
    Button* m_btn;
    Action m_action = Action::END;
    Key m_key = Key::ESC;
    bool m_selecte = false;
};

