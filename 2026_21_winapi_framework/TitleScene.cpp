#include "pch.h"
#include "TitleScene.h"
#include "UIElement.h"
#include "Text.h"
#include "Button.h"
#include "SceneManager.h"

void TitleScene::Init()
{
	Text* title = AddObject<Text>(Layer::Text);
	title->SetAnchor({ Anchor::Stretch, Anchor::Center });
	title->SetRect({ 0, 100, 0, 200 });
	title->SetText(L"안녕하세요");

	Button* startBtn = AddObject<Button>(Layer::UI);
	startBtn->SetAnchor({ Anchor::Center, Anchor::Center });
	startBtn->SetRect({ 0, 0, 200, 50 });
	startBtn->SetText(L"시작");
	startBtn->RegisterClickDown([this]() {LoadGameScene(); });

	Button* settingBtn = AddObject<Button>(Layer::UI);
	settingBtn->SetAnchor({ Anchor::Center, Anchor::Center });
	settingBtn->SetRect({ 0, -100, 200, 50 });
	settingBtn->SetText(L"설정");
	settingBtn->RegisterClickDown([this]() {LoadSettingScene(); });
}

void TitleScene::LoadGameScene()
{
	GET_SINGLE(SceneManager)->LoadScene(L"GameScene");

}

void TitleScene::LoadSettingScene()
{
	GET_SINGLE(SceneManager)->LoadScene(L"SettingScene");
}
