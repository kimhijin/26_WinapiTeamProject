#include "pch.h"
#include "Explosion.h"
#include "CircleCollider.h"
#include "IDamageable.h"
#include "Tower.h"

Explosion::Explosion()
{
	CircleCollider* collider = AddComponent<CircleCollider>();
	collider->SetTrigger(true);
}

void Explosion::Init(float radius, int damage)
{
	SetSize({ radius * 2.f, radius * 2.f });
	m_damage = damage;
}

void Explosion::Update()
{
	m_timer += fDT;
	if (m_timer >= m_duration)
		Destroy();
}

void Explosion::OnCollisionEnter(Collider* other)
{
	// 데미지 한 번만 들어가게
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

void Explosion::Render(HDC hdc)
{
	float t = std::min(m_timer / (m_duration * 0.5f), 1.f);
	Vector2 size = GetSize() * t;

	HBRUSH brush = ::CreateSolidBrush(RGB(255, 140, 0));
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	{
		GDISelector pen(hdc, PenType::Red);
		Utils::DrawEllipse(hdc, GetPos(), size);
	}
	::SelectObject(hdc, oldBrush);   // 원래 브러시로 되돌린 뒤
	::DeleteObject(brush);           // 만든 브러시 해제
}
