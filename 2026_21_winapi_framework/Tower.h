#pragma once
#include "Object.h"
class Texture;
class Tower :
    public Object
{
public:
    Tower();
    void Render(HDC hdc) override;
public:
    void TakeDamage(int damage);
    void Heal(int amount);
    int  GetHp() const { return m_hp; }
    int  GetMaxHp() const { return m_maxHp; }
    void SetMaxHp(int maxHp) { m_maxHp = maxHp; m_hp = maxHp; }
    bool IsBroken() const { return m_hp <= 0; }
private:
    Texture* m_tex = nullptr;
    int m_maxHp = 100;
    int m_hp = 100;
};
