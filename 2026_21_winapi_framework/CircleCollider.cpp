#include "pch.h"
#include "CircleCollider.h"
#include "Object.h"
CircleCollider::CircleCollider(float radius)
    : Collider(ColliderType::Circle)
    , m_radius(radius)
{
}

float CircleCollider::GetRadius() const
{
    // 마찬가지
    if (m_radius > 0.f)
        return m_radius * m_ratio;
    return (GetOwner()->GetSize().x / 2.f) * m_ratio;
}

bool CircleCollider::IsPointInside(Vector2 point)
{
    return Vector2::Distance(GetOwner()->GetPos(), point) <= GetRadius();
}

Vector2 CircleCollider::GetNormal(Vector2 point) const
{
    Vector2 n = (point - GetOwner()->GetPos()).Normalized();
    return n.LengthSquared() > 0.f ? n : Vector2{ 0.f, -1.f };   // 정중앙이면 위로
}
