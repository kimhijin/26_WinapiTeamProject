#pragma once
#include"Object.h"

class RopeRigidbody;
class SkillControl;
struct CastInfo;
class Enemy;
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
	float m_speed = 20;
	Object* m_prevRopeTarget = nullptr;
	Enemy* m_ropeTarget = nullptr;
	Texture* m_tex;

};

