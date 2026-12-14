#pragma once
#include "Object.h"
#include "IDamageable.h"
class Rigidbody;
class Tower;
class Texture;
class HealthModule;
// 모든 적의 부모 클래스.
// 공통 기능(체력, 타워 추적, 넉백, 타워 충돌, 렌더)은 여기서 처리하고
// 종류마다 다른 부분은 가상 함수(Act, OnReachTower 등)를 자식이 재정의해서 바꾼다.
class Enemy :
    public Object, public IDamageable
{
public:
    Enemy();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
public:
    void SetTarget(Tower* target) { m_target = target; }
    void SetSpeed(float speed) { m_speed = speed; }
    void ApplyDamage(int damage) override;
    // 밀쳐내기: impulse 만큼 튕겨 나가고(무거울수록 덜 밀림) 잠시 스스로 못 움직인다.
    // 플레이어 공격 등 "미는 쪽"에서 호출한다.
    virtual void Knockback(Vector2 impulse);
    bool IsKnockback() const { return m_knockbackTimer > 0.f; }
protected:
    // 자식 생성자에서 종류별 능력치를 한 번에 정한다
    void SetStats(const wstring& texKey, Vector2 size, int maxHp, float speed, int damage);
    // 매 프레임 할 행동 (기본: 타워로 직진)
    virtual void Act(Vector2 dirToTarget);
    // 타워에 닿았을 때 (기본: 데미지 주고 사라짐)
    virtual void OnReachTower(Tower* tower);
    void DrawHpBar(HDC hdc);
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
};
