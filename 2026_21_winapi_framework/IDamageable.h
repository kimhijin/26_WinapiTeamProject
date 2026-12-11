#pragma once
class IDamageable
{
public:
	~IDamageable() = default;
public:
	virtual void ApplyDamage(int damage) = 0;
};