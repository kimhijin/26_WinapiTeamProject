#pragma once
#include "Scene.h"
#include "SceneManager.h"
class SettingScene : public Scene
{
public:
	void Init() override;
private:
	void ExitSetting();
};

