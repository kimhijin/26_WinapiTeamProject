#include "pch.h"
#include "Explosion.h"
#include "CircleCollider.h"
#include "IDamageable.h"
#include "Tower.h"
#include "Animator.h"

Explosion::Explosion()
{
	CircleCollider* collider = AddComponent<CircleCollider>();
	collider->SetTrigger(true);

	// 64x64 짜리 4칸 시트. 그림은 오브젝트 크기(폭발 범위)에 맞춰 늘려서 그려진다
	m_anim = AddComponent<Animator>();
	Animation* ani = m_anim->AddAnimation(L"Explosion", L"Explosion", { 0, 0 }, { 64, 64 }, { 64, 0 }, 4, m_frameTime, false);
	ani->SetEndEvent([this]() { Destroy(); });
	m_anim->Play(L"Explosion");
}

void Explosion::Init(float radius, int damage)
{
	SetSize({ radius * 2.f, radius * 2.f });
	m_damage = damage;
}

void Explosion::OnCollisionEnter(Collider* other)
{
	Object* target = other->GetOwner();
	if (IsDead() || target->IsDead())
		return;

	if (IDamageable* damageable = dynamic_cast<IDamageable*>(target))
	{
		damageable->ApplyDamage(m_damage);
		return;
	}
	if (Tower* tower = dynamic_cast<Tower*>(target))
		tower->TakeDamage(m_damage);
}
