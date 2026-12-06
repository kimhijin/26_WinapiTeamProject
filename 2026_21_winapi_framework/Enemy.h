#pragma once
#include "Object.h"
class Rigidbody;
class Tower;
class Texture;
class Enemy :
    public Object
{
public:
    Enemy();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
public:
    void SetTarget(Tower* target) { m_target = target; }
    void SetSpeed(float speed) { m_speed = speed; }
    void SetMaxHp(int maxHp) { m_maxHp = maxHp; m_hp = maxHp; }
    void TakeDamage(int damage);
    int  GetHp() const { return m_hp; }
private:
    Rigidbody* m_rb = nullptr;
    Texture* m_tex = nullptr;
    bool m_flipX = false;
    Tower* m_target = nullptr;
    float m_speed = 60.f;
    int m_maxHp = 3;
    int m_hp = 3;
    int m_damage = 10;
};
