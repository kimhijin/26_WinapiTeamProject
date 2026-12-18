#include "pch.h"
#include "SniperBullet.h"
#include "Rigidbody.h"
#include "CircleCollider.h"
#include "Tower.h"
#include "Enemy.h"

SniperBullet::SniperBullet()
{
	SetSize({ 6, 6 });
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(false);
	m_rb->SetAirDrag(0.f);

	CircleCollider* collider = AddComponent<CircleCollider>();
	collider->SetTrigger(true);
}

void SniperBullet::Init(Vector2 velocity, int damage)
{
	m_velocity = velocity;
	m_rb->SetVelocity(velocity);
	m_damage = damage;
}

void SniperBullet::Update()
{
	// 시간 정지 중에는 공중에 멈춰 있다
	m_rb->SetVelocity(Enemy::IsFrozen() ? Vector2{} : m_velocity);
	if (Enemy::IsFrozen())
		return;
	m_lifeTime -= fDT;
	if (m_lifeTime <= 0.f)
		Destroy();
}

void SniperBullet::OnCollisionEnter(Collider* other)
{
	if (IsDead())
		return;
	Tower* tower = dynamic_cast<Tower*>(other->GetOwner());
	if (tower == nullptr)
		return;
	tower->ApplyDamage(m_damage);
	Destroy();
}

void SniperBullet::Render(HDC hdc)
{
	Utils::FillColorRect(hdc, GetPos(), GetSize(), RGB(255, 140, 0));
}
