#pragma once
#include "Object.h"
class Rigidbody;
// 저격수가 쏘는 탄환. 정해진 방향으로 날아가다가 타워에 맞으면 데미지를 주고 사라진다.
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
    int m_damage = 5;
    float m_lifeTime = 3.f;   // 아무것도 못 맞히면 이 시간 뒤에 사라짐
};
