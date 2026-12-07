#include "pch.h"
#include "EnemySpawner.h"
#include "SceneManager.h"
#include "Enemy.h"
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

	Enemy* enemy = scene->AddObject<Enemy>(Layer::Enemy);
	enemy->SetPos(pos);
	enemy->SetTarget(m_target);
}

float EnemySpawner::RandomRange(float min, float max)
{
	float t = (float)rand() / (float)RAND_MAX;	// 0.0 ~ 1.0
	return min + (max - min) * t;				// min ~ max
}
