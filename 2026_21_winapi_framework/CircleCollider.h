	#pragma once
	#include "Collider.h"
	// 원은 돌아도 달라지는거 없음
class CircleCollider : public Collider
{
public:
	CircleCollider(float radius = 0.f);
	float GetRadius() const;
	bool IsPointInside(Vector2 point) override;
	Vector2 GetNormal(Vector2 point) const override;
private:
	float m_radius;
};