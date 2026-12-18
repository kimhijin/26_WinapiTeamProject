#pragma once
#include "Scene.h"
class TitleScene :
    public Scene
{
public:
    void Init() override;
private:
    void LoadGameScene();
    void LoadSettingScene();
};

