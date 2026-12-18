#pragma once
#include "Object.h"
class Animator;
class Explosion :
    public Object
{
public:
    Explosion();
    void OnCollisionEnter(Collider* other) override;
public:
    void Init(float radius, int damage);
private:
    int m_damage = 10;
    Animator* m_anim = nullptr;
    float m_frameTime = 0.08f;   // 한 칸 보여주는 시간 (4칸이라 0.32초 동안 보임)
};
