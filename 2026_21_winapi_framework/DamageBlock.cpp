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
        return;                                      

    Rigidbody* eRb = enemy->GetComponent<Rigidbody>();
    Vector2 v = eRb->GetVelocity();              
    Vector2 normal = m_box->GetNormal(other->GetCenter());

    float impact = -v.Dot(normal);                   
    if (impact <= 0.f)
        return;                                     

    Vector2 reflected = v - normal * (2.f * v.Dot(normal));
    enemy->Knockback(reflected.Normalized() * WALL_BOUNCE_SPEED);

    if (impact >= WALL_DAMAGE_MIN_SPEED)
    {
        int damage = 1 + (int)(impact * WALL_DAMAGE_PER_SPEED);
        enemy->ApplyDamage(damage);
    }
}