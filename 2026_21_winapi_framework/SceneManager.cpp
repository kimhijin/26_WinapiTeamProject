#include "pch.h"
#include "SceneManager.h"
#include "CollisionManager.h"
#include "HjScene.h"
void SceneManager::Init()
{
	RegisterScene<HjScene>(L"HJ");
	LoadScene(L"HJ");
}

void SceneManager::LoadScene(const wstring& sceneName)
{
	auto iter = m_scenes.find(sceneName);
	if (iter == m_scenes.end())
		return;
	m_nextScene = iter->second.get();

}
void SceneManager::Release()
{
	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();
	m_scenes.clear();
	m_curScene = nullptr;
}

void SceneManager::Update()
{
	if (m_curScene != nullptr)
		m_curScene->Update();
}

void SceneManager::Render(HDC hdc)
{
	//int* ptr = new int;
	if (m_curScene != nullptr)
		m_curScene->Render(hdc);
}


void SceneManager::RemoveDeadObjects()
{
	if (m_curScene != nullptr)
		m_curScene->RemoveDeadObjects();
}

void SceneManager::Flush()
{
	if (m_curScene != nullptr)
		m_curScene->Flush();
	if (m_nextScene == nullptr)
		return;

	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();

	m_curScene = m_nextScene;
	m_nextScene = nullptr;
	Time::Reset();


	m_curScene->Init();
	m_curScene->Flush();
}

void SceneManager::FixedUpdate(float dt)
{
	if (m_curScene != nullptr)
		m_curScene->FixedUpdate(dt);
}