#pragma once
#include "Object.h"
class DamageBlock :
    public Object
{
public:
    DamageBlock();
    void OnCollisionEnter(Collider* other) override;
};

