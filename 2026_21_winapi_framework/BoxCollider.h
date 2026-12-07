#pragma once
#include "Collider.h"

// 박스 (각 없으면 AABB, 있으면 OBB)
class BoxCollider : public Collider
{
public:
	BoxCollider(Vector2 size = {});
	Vector2 GetSize() const;
	bool IsPointInside(Vector2 point);
private:
	Vector2 m_size;
};