#pragma once
#include"Object.h"
class Rigidbody;
class HitObject : public Object
{
public:
	HitObject();
	void Update() override;
	void Render(HDC hdc) override;
private:
	Rigidbody* m_rb;

};

