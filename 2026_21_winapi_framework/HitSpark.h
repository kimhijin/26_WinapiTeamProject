#pragma once
#include "Object.h"
class Animator;

// 적이 맞은 자리에 한 번 터지고 사라지는 이펙트
class HitSpark :
    public Object
{
public:
    HitSpark();
private:
    Animator* m_anim = nullptr;
    float m_frameTime = 0.05f;   // 한 칸 보여주는 시간
    float m_scale = 1.5f;
};
