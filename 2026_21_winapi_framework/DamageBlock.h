#pragma once
#include "Object.h"
class BoxCollider;
class DamageBlock :
    public Object
{
public:
    DamageBlock();
    void OnCollisionEnter(Collider* other) override;
private:
    BoxCollider* m_box;
};

