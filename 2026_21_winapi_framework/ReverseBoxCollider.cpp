#include "pch.h"
#include "ReverseBoxCollider.h"
#include "Object.h"

ReverseBoxCollider::ReverseBoxCollider(Vector2 size)
	:Collider(ColliderType::ReverseBox)
	, m_size(size)
{
}

Vector2 ReverseBoxCollider::GetSize() const
{
	//::IntersectRect();
	// 콜라이더 사이즈 정했으면 그걸로
	if (m_size.x > 0.f && m_size.y > 0.f)
		return m_size;
	return GetOwner()->GetSize();
}

bool ReverseBoxCollider::IsPointInside(Vector2 point)
{
	Vector2 size = GetSize();
	Vector2 pos = GetOwner()->GetPos();
	return point.x <= pos.x - (size.x / 2) ||
		point.x >= pos.x + (size.x / 2) ||
		point.y <= pos.y - (size.y / 2) ||
		point.y >= pos.y + (size.y / 2);
}
