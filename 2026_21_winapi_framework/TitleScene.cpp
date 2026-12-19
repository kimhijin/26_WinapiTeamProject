#include "pch.h"
#include "TitleScene.h"
#include "UIElement.h"
#include "Panel.h"
#include "Button.h"
#include "SceneManager.h"
#include "SettingUI.h"
#include "AnimationObj.h"
#include "SoundManager.h"

void TitleScene::Init()
{
	m_title = AddObject<Panel>(Layer::UI);
	m_title->SetAnchor({ Anchor::LeftTop, Anchor::Center });
	m_title->SetPivot({ 0,0.5f });
	m_title->SetRect({ 30, 80, 240, 138 });	// Logo.bmp 비율(520x300)에 맞춤
	m_title->SetTexture(L"Logo");

	m_startBtn = AddObject<Button>(Layer::UI);
	m_startBtn->SetAnchor({ Anchor::LeftTop, Anchor::Center });
	m_startBtn->SetPivot({ 0,0.5f });
	m_startBtn->SetRect({ 50, -20, 200, 50 });
	m_startBtn->SetTexture(L"Button");
	m_startBtn->SetText(L"시작");
	m_startBtn->RegisterClickDown([this]() {LoadGameScene(); });

	m_settingBtn = AddObject<Button>(Layer::UI);
	m_settingBtn->SetAnchor({ Anchor::LeftTop, Anchor::Center });
	m_settingBtn->SetPivot({ 0,0.5f });
	m_settingBtn->SetRect({ 50, -100, 200, 50 });
	m_settingBtn->SetTexture(L"Button");
	m_settingBtn->SetText(L"설정");
	m_settingBtn->RegisterClickUp([this]() {OpenSettingUI(); });

	AnimationObj* obj = AddObject<AnimationObj>(Layer::UI);
	obj->SetPos({ 450, 180 });
	obj->Init(L"TitlePlayer", { 128, 128 }, 16, 0.139f);
	obj->SetSize({ 200,200 });	// Init이 칸 크기로 맞추니까 그 다음에

	m_settingUI = AddObject<SettingUI>(Layer::Setting);
	m_settingUI->RegisterClose([this]() {CloseSettingUI(); });
	m_settingUI->SetActive(false);

	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\bgm_rhythm.mp3");
}

void TitleScene::LoadGameScene()
{
	GET_SINGLE(SoundManager)->StopBGM();
	GET_SINGLE(SoundManager)->StopBGM();
	GET_SINGLE(SceneManager)->LoadScene(L"GameScene");
}

void TitleScene::OpenSettingUI()
{
	m_startBtn->SetActive(false);
	m_settingBtn->SetActive(false);
	m_settingUI->SetActive(true);
}

void TitleScene::CloseSettingUI()
{
	m_startBtn->SetActive(true);
	m_settingBtn->SetActive(true);
}
