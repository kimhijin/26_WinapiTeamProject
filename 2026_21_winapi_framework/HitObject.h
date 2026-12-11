#pragma once
#include"Object.h"
#include "IDamageable.h"
class Rigidbody;
class HitObject : public Object, public IDamageable
{
public:
	HitObject();
	void Update() override;
	void Render(HDC hdc) override;
public:
	void ApplyDamage(int damage) override;
private:
	Rigidbody* m_rb;

};

