#pragma once
#include "Object.h"
// 블랙홀: 범위 안의 적을 중심으로 끌어당기고, 일정 간격으로 데미지를 준다.
class BlackHole :
    public Object
{
public:
    BlackHole();
    void Update() override;
    void FixedUpdate(float dt) override;
    void Render(HDC hdc) override;
    void OnCollisionStay(Collider* other) override;
private:
    float m_radius = 80.f;
    float m_pullPower = 900.f;  // 1초에 더해지는 끌어당기는 힘
    int m_damage = 1;
    float m_tickInterval = 0.5f;
    float m_tickTimer = 0.f;
    bool m_tickNow = false;     // 이번 물리 틱에 데미지를 주나
    float m_duration = 4.f;
    float m_timer = 0.f;
};
