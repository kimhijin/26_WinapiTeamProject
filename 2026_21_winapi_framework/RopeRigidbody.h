#pragma once
#include "Rigidbody.h"
class RopeRigidbody :
    public Rigidbody
{
public:
    void FixedUpdate(float dt) override;
    void ApplyRopeVelocity(float dt);
    Vector2 GetRopeVelocity();
public:
    const Vector2 GetRopePos() const { return m_ropePos; }
    const bool GetIsRoping() const { return m_isRoping; }
    const float GetRopeLength() const { return m_ropeLength; }
    void SetRopePos(Vector2 ropePos) { m_ropePos = ropePos; }
    void SetRopeLength(float length) { m_ropeLength = length; }
    void SetIsRoping(bool isRoping) { m_isRoping = isRoping; }
    void MaxRopeLSetCurL();
    void DecreaseRopeLength();
private:
    Vector2 m_ropePos = { 0.f,0.f };
    float m_ropeLength = 0.f; 
    bool m_isRoping = false;
};

