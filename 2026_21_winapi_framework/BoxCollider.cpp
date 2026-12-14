#include "pch.h"
#include "BoxCollider.h"
#include "Object.h"
BoxCollider::BoxCollider(Vector2 size)
	: Collider(ColliderType::Box)
	, m_size(size)
{
}

Vector2 BoxCollider::GetSize() const
{
	//::IntersectRect();
	// 콜라이더 사이즈 정했으면 그걸로
	if (m_size.x > 0.f && m_size.y > 0.f)
		return m_size * m_ratio;
	return (GetOwner()->GetSize()) * m_ratio;
}

bool BoxCollider::IsPointInside(Vector2 point)
{
	Vector2 size = GetSize();
	Vector2 pos = GetOwner()->GetPos();
	return point.x >= pos.x - (size.x/2) &&
		point.x <= pos.x + (size.x / 2) &&
		point.y >= pos.y - (size.y / 2) &&
		point.y <= pos.y + (size.y / 2);
}


Vector2 BoxCollider::GetNormal(Vector2 point) const
{
	Vector2 d = point - GetOwner()->GetPos();
	Vector2 half = GetSize() / 2.f;
	float nx = d.x / half.x;
	float ny = d.y / half.y;
	if (std::fabs(nx) > std::fabs(ny))
		return { nx > 0.f ? 1.f : -1.f, 0.f };
	return { 0.f, ny > 0.f ? 1.f : -1.f };
}
