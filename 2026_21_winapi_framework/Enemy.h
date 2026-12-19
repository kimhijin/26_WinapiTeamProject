#pragma once
#include "Object.h"
#include "IDamageable.h"
class Rigidbody;
class Tower;
class Texture;
class HealthModule;
class Enemy :
    public Object, public IDamageable
{
public:
    Enemy();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
    void OnCollisionStay(Collider* other) override;
public:
    void SetTarget(Tower* target) { m_target = target; }
    void SetSpeed(float speed) { m_speed = speed; }
    void ApplyDamage(int damage) override;
    // 밀쳐내기: impulse 만큼 튕겨 나가고(무거울수록 덜 밀림) 잠시 스스로 못 움직인다.
    // 플레이어 공격 등 "미는 쪽"에서 호출한다.
    virtual void Knockback(Vector2 impulse);
    bool IsKnockback() const { return m_knockbackTimer > 0.f; }
    // 시간 정지 아이템: 모든 적이 함께 멈춘다. 겹쳐 먹어도 되게 횟수로 센다
    static void Freeze() { ++s_freezeCount; }
    static void Unfreeze() { --s_freezeCount; }
    static bool IsFrozen() { return s_freezeCount > 0; }
protected:
    void SetStats(const wstring& texKey, Vector2 size, int maxHp, float speed, int damage);
    // 매 프레임 할 행동 (기본: 타워로 직진)
    virtual void Act(Vector2 dirToTarget);
    // 타워에 닿았을 때 (기본: 데미지 주고 사라짐)
    virtual void OnReachTower(Tower* tower);
    void DrawBody(HDC hdc);
    void KeepInside();
    void DrawHpBar(HDC hdc);
    void DropItem();
protected:
    Rigidbody* m_rb = nullptr;
    Texture* m_tex = nullptr;
    bool m_flipX = false;
    Tower* m_target = nullptr;
    float m_speed = 60.f;
    HealthModule* m_health = nullptr;
    int m_damage = 10;
    float m_knockbackTimer = 0.f;
    float m_knockbackTime = 0.4f;   // 밀려나는 동안 스스로 못 움직이는 시간
    float m_knockbackDrag = 5.f;    // 밀려나는 동안 켜 둘 공기저항
    int m_dropChance = 30;          // 죽을 때 아이템을 떨어뜨릴 확률(%)
    float m_wallBump = 20.f;        // 벽에 튕길 때 창이 늘어나는 양(화면 픽셀)
    float m_wallShakePower = 5.f;   // 벽에 튕길 때 쉐이크
    float m_wallShakeTime = 0.15f;
    float m_hitFlashTimer = 0.f;
    float m_hitFlashTime = 0.1f;    // 맞았을 때 빨갛게 보이는 시간
    COLORREF m_hitFlashColor = RGB(255, 0, 0);
    float m_hitSoundVolume = 1.f;   // 플레이어/벽에 부딪힐 때 소리 크기 (0~1)
    float m_dieSoundVolume = 1.f;   // 죽을 때 소리 크기 (0~1)
private:
    static inline int s_freezeCount = 0;
};
