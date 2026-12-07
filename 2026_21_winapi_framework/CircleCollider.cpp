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
        return m_radius;
    return GetOwner()->GetSize().x / 2.f;
}

bool CircleCollider::IsPointInside(Vector2 point)
{
    return Vector2::Distance(GetOwner()->GetPos(), point) <= GetRadius();
}
