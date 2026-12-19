#pragma once
#include "Enemy.h"
// 자폭 적: 타워로 다가오다가 닿으면 폭발한다.
// 밀쳐지면 점화되어 그 자리에서 깜빡이다가 일정 시간 뒤에 폭발한다.
// 폭발은 주변의 타워와 적 모두에게 피해를 준다.
class BomberEnemy :
    public Enemy
{
public:
    BomberEnemy();
    void Update() override;
    void Render(HDC hdc) override;
    void Knockback(Vector2 impulse) override;
protected:
    void Act(Vector2 dirToTarget) override;
    void OnReachTower(Tower* tower) override;
private:
    void Explode();
private:
    bool m_armed = false;          // 점화되었나
    float m_fuseTime = 1.5f;       // 점화 후 폭발까지 시간
    float m_fuseTimer = 0.f;
    float m_explosionRadius = 60.f;
    float m_explodeShakePower = 12.f;  // 터질 때 쉐이크
    float m_explodeShakeTime = 0.35f;
    float m_explodeSoundVolume = 1.f;  // 터질 때 소리 크기 (0~1)
};
