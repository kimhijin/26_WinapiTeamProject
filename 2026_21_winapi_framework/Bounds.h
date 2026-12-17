#pragma once
#include "Object.h"
class Rigidbody;
class DamageBlock;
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
    DamageBlock* m_walls[4] = {};   // 위, 아래, 왼쪽, 오른쪽
    Vector2 m_wallBasePos[4];       // 창이 안 늘어났을 때 벽 위치
};

