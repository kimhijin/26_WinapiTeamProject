#pragma once
#include "Object.h"
class Rigidbody;
class SniperBullet :
    public Object
{
public:
    SniperBullet();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
public:
    void Init(Vector2 velocity, int damage);
private:
    Rigidbody* m_rb = nullptr;
    Vector2 m_velocity;
    int m_damage = 5;
    float m_lifeTime = 3.f;   // 아무것도 못 맞히면 이 시간 뒤에 사라짐
};
