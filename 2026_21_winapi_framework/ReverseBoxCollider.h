#pragma once
#include "Collider.h"
class ReverseBoxCollider :Collider
{
public:
	ReverseBoxCollider(Vector2 size = {});
	Vector2 GetSize() const;
	bool IsPointInside(Vector2 point);
private:
	Vector2 m_size;

};

