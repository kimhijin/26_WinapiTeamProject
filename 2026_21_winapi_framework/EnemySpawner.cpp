#include "pch.h"
#include "EnemySpawner.h"
#include "SceneManager.h"
#include "Enemy.h"
#include "TankEnemy.h"
#include "SniperEnemy.h"
#include "BomberEnemy.h"
#include "Tower.h"

EnemySpawner::EnemySpawner()
{
	srand((unsigned int)time(nullptr));
}

void EnemySpawner::Update()
{
	if (m_target == nullptr || m_target->IsBroken())
		return;

	m_timer += fDT;
	if (m_timer >= m_interval)
	{
		m_timer -= m_interval;
		Spawn();
	}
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
	// 저격수는 움직이지 않으니 화면 밖에 생기면 안 보이는 곳에서 계속 쏜다 -> 화면 안으로 당겨 놓는다
	if (dynamic_cast<SniperEnemy*>(enemy) != nullptr)
	{
		constexpr float MARGIN = 24.f;
		pos.x = std::clamp(pos.x, MARGIN, WINDOW_WIDTH - MARGIN);
		pos.y = std::clamp(pos.y, MARGIN, WINDOW_HEIGHT - MARGIN);
	}
	enemy->SetPos(pos);
	enemy->SetTarget(m_target);
}

// 확률에 따라 적 종류를 골라 생성한다. 자식 클래스 포인터를 Enemy* 로 받아(업캐스팅) 똑같이 다룬다
Enemy* EnemySpawner::CreateRandomEnemy(Scene* scene)
{
	int r = rand() % 100;	// 0 ~ 99
	if (r < 45)
		return scene->AddObject<Enemy>(Layer::Enemy);			// 45%
	if (r < 65)
		return scene->AddObject<TankEnemy>(Layer::Enemy);		// 20%
	if (r < 80)
		return scene->AddObject<SniperEnemy>(Layer::Enemy);	// 15%
	return scene->AddObject<BomberEnemy>(Layer::Enemy);			// 20%
}

float EnemySpawner::RandomRange(float min, float max)
{
	float t = (float)rand() / (float)RAND_MAX;	// 0 ~ 1
	return min + (max - min) * t;				// min ~ max
}
