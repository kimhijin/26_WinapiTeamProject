#include "pch.h"
#include "EnemySpawner.h"
#include "SceneManager.h"
#include "Enemy.h"
#include "TankEnemy.h"
#include "SniperEnemy.h"
#include "BomberEnemy.h"
#include "Tower.h"

constexpr float REST_TIME = 3.f;	// 웨이브 사이 쉬는 시간

EnemySpawner::EnemySpawner()
{
	srand((unsigned int)time(nullptr));
}

void EnemySpawner::Update()
{
	if (m_target == nullptr || m_target->IsBroken())
		return;

	m_timer += fDT;

	// 쉬는 시간이 끝나면 다음 웨이브 시작
	if (m_resting)
	{
		if (m_timer >= REST_TIME)
			StartWave(m_wave + 1);
		return;
	}

	if (m_timer >= m_interval)
	{
		m_timer -= m_interval;
		Spawn();
		// 이번 웨이브 수만큼 다 만들었으면 쉬는 시간으로
		if (++m_spawned >= m_waveCount)
		{
			m_resting = true;
			m_timer = 0.f;
		}
	}
}

// 난이도 설정
void EnemySpawner::StartWave(int wave)
{
	m_wave = wave;
	m_waveCount = 5 + (wave - 1) * 3;
	m_interval = std::max(0.4f, 1.5f - (wave - 1) * 0.1f);
	m_spawned = 0;
	m_timer = 0.f;
	m_resting = false;
}

void EnemySpawner::Render(HDC hdc)
{
	if (m_wave > 0)
		Utils::DrawTextColorBox(hdc, { 40.f, 12.f }, { 80.f, 16.f }, std::format(L"WAVE {}", m_wave));
	if (m_resting && m_target != nullptr && !m_target->IsBroken())
		Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, 40.f }, { 200.f, 16.f },
			std::format(L"NEXT WAVE {}  ({})", m_wave + 1, (int)std::ceil(REST_TIME - m_timer)));
}

void EnemySpawner::Spawn()
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return;

	float angle = RandomRange(0.f, 2.f * PI);
	float radius = RandomRange(m_minRadius, m_maxRadius);
	Vector2 pos = m_target->GetPos() + Vector2::FromAngle(angle) * radius;

	Enemy* enemy = CreateRandomEnemy(scene);
	enemy->SetPos(pos);
	enemy->SetTarget(m_target);
}

// 가중치에 따라 적 종류를 골라 생성
Enemy* EnemySpawner::CreateRandomEnemy(Scene* scene)
{
	int basic = 45;
	int tank = m_wave >= 2 ? 20 : 0;
	int bomber = m_wave >= 3 ? 20 : 0;
	int sniper = m_wave >= 4 ? 15 : 0;

	int r = rand() % (basic + tank + bomber + sniper);
	if (r < basic)
		return scene->AddObject<Enemy>(Layer::Enemy);
	r -= basic;
	if (r < tank)
		return scene->AddObject<TankEnemy>(Layer::Enemy);
	r -= tank;
	if (r < bomber)
		return scene->AddObject<BomberEnemy>(Layer::Enemy);
	return scene->AddObject<SniperEnemy>(Layer::Enemy);
}

float EnemySpawner::RandomRange(float min, float max)
{
	float t = (float)rand() / (float)RAND_MAX;	// 0 ~ 1
	return min + (max - min) * t;				// min ~ max
}
