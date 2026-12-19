#pragma once
#include "Scene.h"
class Text;
class Button;
class SettingUI;
class TitleScene :
    public Scene
{
public:
    void Init() override;
private:
    void LoadGameScene();
    void OpenSettingUI();
    void CloseSettingUI();
private:
    Text* m_title;
    Button* m_startBtn;
    Button* m_settingBtn;
    SettingUI* m_settingUI = nullptr;
};

