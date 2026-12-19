#pragma once
#include "Object.h"
#include "IDamageable.h"
class Texture;
class Tower :
    public Object, public IDamageable
{
public:
    Tower();
    void Update() override;
    void Render(HDC hdc) override;
public:
    void ApplyDamage(int damage) override;
    void Heal(int amount);
    int  GetHp() const { return m_hp; }
    int  GetMaxHp() const { return m_maxHp; }
    void SetMaxHp(int maxHp) { m_maxHp = maxHp; m_hp = maxHp; m_displayHp = (float)maxHp; }
    bool IsBroken() const { return m_hp <= 0; }
private:
    Texture* m_tex = nullptr;
    int m_maxHp = 100;
    int m_hp = 100;
    float m_displayHp = 100.f;     // 화면에 보여줄 체력 (m_hp 를 천천히 따라감)
    float m_hpLerpSpeed = 5.f;
    float m_hitShakePower = 6.f;   // 공격받을 때 쉐이크
    float m_hitShakeTime = 0.2f;
    float m_hitSoundVolume = 1.f;  // 공격받을 때 소리 크기 (0~1)
};
