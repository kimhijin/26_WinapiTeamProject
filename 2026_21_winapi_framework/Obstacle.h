#pragma once
#include"Object.h"
class Obstacle : public Object
{
public:
	Obstacle();
public:
	void Update() override;
	void Render(HDC hdc) override;
};

