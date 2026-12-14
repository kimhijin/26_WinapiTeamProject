#include "pch.h"
#include "RopeRigidbody.h"
#include "Object.h"

void RopeRigidbody::FixedUpdate(float dt)
{
	// fixedupdate-> resolve
	bool grounded = m_grounded;
	m_grounded = false;

	// 키네마틱은 무시
	if (m_isKinematic)
	{
		m_force = {};
		return;
	}

	// 힘 -> 가속도 -> 속도
	Vector2 accel = m_force / m_mass;
	m_velocity += accel * dt;

	if (m_useGravity)
		m_velocity += m_gravity * dt;

	// 마찰력 적용
	if (grounded)
	{
		float t = std::min(m_friction * dt, 1.f);
		m_velocity.x = std::lerp(m_velocity.x, 0.f, t);
	}

    if (m_isRoping)
        ApplyRopeVelocity(dt);

	// 공중 감속
	float t = std::min(m_airDrag * dt, 1.f);
	m_velocity.x = std::lerp(m_velocity.x, 0.f, t);
	m_velocity.y = std::lerp(m_velocity.y, 0.f, t);

	// 속도 제한
	m_velocity.x = std::clamp(m_velocity.x, -m_maxVelocity.x, m_maxVelocity.x);
	m_velocity.y = std::clamp(m_velocity.y, -m_maxVelocity.y, m_maxVelocity.y);

	// 속 x 시 나왔으니 이걸로 거 반영
	GetOwner()->Translate(m_velocity * dt);

	// 힘이 계속 쌓이지 않도록 비운다.
	m_force = {};
}

void RopeRigidbody::ApplyRopeVelocity(float dt)
{
    Vector2 ropeVec = GetRopeVelocity();
    Vector2 ropeDir = ropeVec.Normalized();
    float ropeLength = ropeVec.Length();

    if (ropeLength > m_ropeLength)
    {
        Vector2 correctedPos = m_ropePos + (ropeDir * m_ropeLength);
        GetOwner()->SetPos(correctedPos);
    }

    float radialSpeed = m_velocity.Dot(ropeDir);

    if (ropeLength >= m_ropeLength && radialSpeed > 0.f)
    {
        m_velocity -= ropeDir * radialSpeed;
    }
}

Vector2 RopeRigidbody::GetRopeVelocity()
{
	Vector2 playerPos = GetOwner()->GetPos();
    return (playerPos- m_ropePos);
}

void RopeRigidbody::MaxRopeLSetCurL()
{
	float ropeLength = GetRopeVelocity().Length();
	SetRopeLength(std::max(0.1f, ropeLength));
}

void RopeRigidbody::DecreaseRopeLength()
{
	float ropeLength = GetRopeLength();
	SetRopeLength(std::max(0.01f, ropeLength - fDT * 100));
}
