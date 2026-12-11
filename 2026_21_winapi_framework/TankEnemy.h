#pragma once
#include "Enemy.h"
// 피통 큰 적: 크고 느리고 튼튼하다. 무거워서 잘 안 밀린다.
class TankEnemy :
    public Enemy
{
public:
    TankEnemy();
    void Knockback(Vector2 velocity) override;
};
