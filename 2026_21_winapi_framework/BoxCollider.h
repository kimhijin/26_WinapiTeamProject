#pragma once
#include "Collider.h"

class BoxCollider : public Collider
{
public:
	BoxCollider(Vector2 size = {});
	Vector2 GetSize() const;
	bool IsPointInside(Vector2 point);
	Vector2 GetNormal(Vector2 point) const override;
private:
	Vector2 m_size;
};