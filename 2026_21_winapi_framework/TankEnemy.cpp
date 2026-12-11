#include "pch.h"
#include "TankEnemy.h"

TankEnemy::TankEnemy()
{
	SetStats(L"TankEnemy", { 48, 48 }, 15, 35.f, 25);
}

void TankEnemy::Knockback(Vector2 velocity)
{
	// 무거우니까 40% 만 밀린다
	Enemy::Knockback(velocity * 0.4f);
}
