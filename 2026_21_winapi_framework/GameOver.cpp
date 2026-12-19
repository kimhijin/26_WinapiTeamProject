#include "pch.h"
#include "GameOver.h"
#include "Tower.h"
#include "Button.h"
#include "SceneManager.h"
#include "CameraShake.h"
#include "SoundManager.h"

GameOver::GameOver()
{
	m_titleFont = ::CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Arial");
}

GameOver::~GameOver()
{
	::DeleteObject(m_titleFont);
}

void GameOver::Update()	
{
	if (m_shown || m_tower == nullptr || !m_tower->IsBroken())
		return;
	Show();
}

void GameOver::Show()
{
	m_shown = true;
	Time::SetScale(0.f);
	CameraShake::Stop();

	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	// Center 앵커: 위치 = 화면 가운데 - (left, top)
	Button* title = scene->AddObject<Button>(Layer::UI);
	title->SetAnchor({ Anchor::Center, Anchor::Center });
	title->SetRect({ 70, -70, 120, 30 });
	title->SetText(L"타이틀로");
	title->RegisterClickDown([]() { GET_SINGLE(SceneManager)->LoadScene(L"TitleScene"); });

	Button* retry = scene->AddObject<Button>(Layer::UI);
	retry->SetAnchor({ Anchor::Center, Anchor::Center });
	retry->SetRect({ -70, -70, 120, 30 });
	retry->SetText(L"다시하기");
	retry->RegisterClickDown([]() { GET_SINGLE(SceneManager)->LoadScene(L"GameScene"); });


	GET_SINGLE(SoundManager)->Play("FAHHH", 1);
	GET_SINGLE(SoundManager)->StopBGM();
}

void GameOver::Render(HDC hdc)
{
	if (!m_shown)
		return;
	Vector2 center = { WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f };
	// 창이 늘어나 있어도 다 덮이게 크게
	Utils::DrawAlpha(hdc, center, { WINDOW_WIDTH * 2.f, WINDOW_HEIGHT * 2.f }, RGB(0, 0, 0), m_dimAlpha);

	HFONT oldFont = (HFONT)::SelectObject(hdc, m_titleFont);
	Utils::DrawTextColorBox(hdc, center + Vector2{ 0.f, -75.f }, { 400.f, 60.f }, L"GAME OVER", RGB(220, 40, 40));
	::SelectObject(hdc, oldFont);
}
