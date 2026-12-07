#pragma once
#include"Object.h"

class RopeRigidbody;
class Player : public Object
{
public:
	Player();
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetSpeed(float speed) { m_speed = speed; }
private:
	Vector2 m_lastDir;
	RopeRigidbody* m_ropeRb;
	float m_dashCooldown = 1.f;
	float m_dsTimer = 0.f; //대쉬 타이머
	float m_speed = 20;
};

