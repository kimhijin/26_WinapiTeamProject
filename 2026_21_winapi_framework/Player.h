#pragma once
#include"Object.h"

class RopeRigidbody;
class SkillControl;
struct CastInfo;
class Player : public Object
{
public:
	Player();
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetSpeed(float speed) { m_speed = speed; }
private:
	void PlayerMove();
	void RopeControl();
	void OnCollisionEnter(Collider* other) override;
private:
	RopeRigidbody* m_ropeRb;
	SkillControl* m_skillCtr;
	CastInfo* m_ropeTargetInfo;
	float m_speed = 20;
};

