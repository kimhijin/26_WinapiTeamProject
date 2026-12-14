#include "pch.h"
#include "DamageBlock.h"
#include "Rigidbody.h"
#include "BoxCollider.h"
#include "IDamageable.h"
#include "GameSettings.h"
#include "Enemy.h"

DamageBlock::DamageBlock()
{
    m_box =AddComponent<BoxCollider>();
    Rigidbody* rb = AddComponent<Rigidbody>();
    rb->SetUseGravity(false);
    rb->SetIsKinematic(true);
    rb->SetMass(1000);
}

void DamageBlock::OnCollisionEnter(Collider* other)
{
    Enemy* enemy = dynamic_cast<Enemy*>(other->GetOwner());
    if (enemy == nullptr || enemy->IsDead() || !enemy->IsKnockback())
        return;                                      // 날아온 적만 (이유는 아래)

    Rigidbody* eRb = enemy->GetComponent<Rigidbody>();
    Vector2 v = eRb->GetVelocity();                   // ① 박기 직전 속도 (Trigger라 Resolve 안 거침)
    Vector2 normal = m_box->GetNormal(other->GetCenter());

    float impact = -v.Dot(normal);                   // 벽으로 박은 세기
    if (impact <= 0.f)
        return;                                      // 벽에서 멀어지는 중이면 무시

    Vector2 reflected = v - normal * (2.f * v.Dot(normal));
    enemy->Knockback(reflected.Normalized() * WALL_BOUNCE_SPEED);

    if (impact >= WALL_DAMAGE_MIN_SPEED)
    {
        int damage = 1 + (int)(impact * WALL_DAMAGE_PER_SPEED);
        enemy->ApplyDamage(damage);
    }
}