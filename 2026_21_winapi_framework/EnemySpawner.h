#pragma once
#include "Object.h"
class Tower;
class Enemy;
class Scene;
class EnemySpawner :
    public Object
{
public:
    EnemySpawner();
    void Update() override;
    void Render(HDC hdc) override;
public:
    void SetTarget(Tower* target) { m_target = target; }
    void SetSpawnRange(float minRadius, float maxRadius)
    {
        m_minRadius = minRadius;
        m_maxRadius = maxRadius;
    }
private:
    void StartWave(int wave);
    void Spawn();
    Enemy* CreateRandomEnemy(Scene* scene);
    float RandomRange(float min, float max);
private:
    Tower* m_target = nullptr;
    float m_interval = 1.5f;	// 이번 웨이브의 생성 간격
    float m_timer = 0.f;
    int m_wave = 0;				// 현재 웨이브 (0 = 아직 시작 전)
    int m_waveCount = 0;		// 이번 웨이브에 생성할 적 수
    int m_spawned = 0;			// 이번 웨이브에 생성한 적 수
    bool m_resting = true;		// 웨이브 사이 쉬는 시간인지
    float m_minRadius = 220.f;
    float m_maxRadius = 320.f;
};
