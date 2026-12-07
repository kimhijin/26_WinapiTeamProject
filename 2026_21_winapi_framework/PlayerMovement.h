#pragma once
#include "Component.h"
#include "Object.h"
class Rigidbody; 
class PlayerMovement :
    public Component
{
public:
    void FixedUpdate(float dt) override;
public:
    void SetRigidbody(Rigidbody* rb) { m_rb = rb; }
    void SetRopePos(Vector2 ropePos) { m_ropePos = ropePos; }
    void SetIsRoping(bool isRoping) { m_isRoping = isRoping; }
    const Vector2 GetRopeDir() { return GetOwner()->GetPos() - m_ropePos; }
private:
    Rigidbody* m_rb = nullptr;
    Vector2 m_ropePos;
    bool m_isRoping =false;
};

