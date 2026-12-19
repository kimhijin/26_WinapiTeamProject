#pragma once
#include "Scene.h"
class Panel;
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
    Panel* m_title;
    Button* m_startBtn;
    Button* m_settingBtn;
    SettingUI* m_settingUI = nullptr;
};

