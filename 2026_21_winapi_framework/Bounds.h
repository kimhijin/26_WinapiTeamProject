#pragma once
#include "Object.h"
class Rigidbody;
class Bounds :
    public Object
{
public:
    Bounds();
public:
    void Update() override;
    void Render(HDC hdc) override;
private:
    Rigidbody* m_rb;
};

