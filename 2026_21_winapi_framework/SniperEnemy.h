#pragma once
#include "Enemy.h"
// 저격수 적: 타워로 다가가다가 타워가 사거리 안에 들어오면 멈춰서,
// 일정 시간 조준한 뒤 타워를 향해 빠른 탄환을 쏜다.
class SniperEnemy :
    public Enemy
{
public:
    SniperEnemy();
    void Render(HDC hdc) override;
protected:
    void Act(Vector2 dirToTarget) override;
private:
    void Fire(Vector2 dir);
private:
    float m_range = 150.f;        // 사거리 (타워 중심까지 거리)
    float m_fireInterval = 3.f;   // 조준(대기) 시간
    float m_aimTimer = 0.f;
    float m_aimLineTime = 0.7f;   // 발사 직전 조준선을 보여 주는 시간
    float m_bulletSpeed = 400.f;
};
