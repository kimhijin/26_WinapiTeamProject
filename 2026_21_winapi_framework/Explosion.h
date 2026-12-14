#pragma once
#include "Object.h"
class Explosion :
    public Object
{
public:
    Explosion();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
public:
    void Init(float radius, int damage);
private:
    int m_damage = 10;
    float m_duration = 0.3f;   // 화면에 남아 있는 시간
    float m_timer = 0.f;
};
