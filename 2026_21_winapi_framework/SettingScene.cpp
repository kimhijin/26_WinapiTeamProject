#include "pch.h"
#include "SettingScene.h"
#include "SaveManager.h"
#include "SceneManager.h"

void SettingScene::Init()
{

}

void SettingScene::ExitSetting()
{
	GET_SINGLE(SaveManager)->OnSaveDatas();
	GET_SINGLE(SceneManager)->LoadScene(L"TitleScene");
}
