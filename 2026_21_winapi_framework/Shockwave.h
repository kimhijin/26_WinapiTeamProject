#pragma once
#include "Object.h"
// 충격파: 생기는 순간 범위 안의 적을 중심에서 바깥으로 밀쳐낸다.
class Shockwave :
    public Object
{
public:
    Shockwave();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
private:
    float m_radius = 250.f;
    float m_power = 600.f;
    float m_duration = 0.4f;
    float m_timer = 0.f;
};
