#pragma once
#include "Object.h"
class Tower;
class Enemy;
class Scene;
// 타워 주변 링(minRadius ~ maxRadius) 안의 랜덤한 위치에 일정 간격으로 적을 생성한다.
class EnemySpawner :
    public Object
{
public:
    EnemySpawner();
    void Update() override;
public:
    void SetTarget(Tower* target) { m_target = target; }
    void SetInterval(float interval) { m_interval = interval; }
    void SetSpawnRange(float minRadius, float maxRadius)
    {
        m_minRadius = minRadius;
        m_maxRadius = maxRadius;
    }
private:
    void Spawn();
    Enemy* CreateRandomEnemy(Scene* scene);
    float RandomRange(float min, float max);
private:
    Tower* m_target = nullptr;
    float m_interval = 1.5f;
    float m_timer = 0.f;
    float m_minRadius = 220.f;
    float m_maxRadius = 320.f;
};
