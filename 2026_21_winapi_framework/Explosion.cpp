#include "pch.h"
#include "Explosion.h"
#include "CircleCollider.h"
#include "Enemy.h"
#include "Tower.h"

Explosion::Explosion()
{
	// 반지름 0 = 크기의 절반. Init 에서 크기를 정하면 범위도 같이 정해진다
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
	// Enter 는 상대마다 한 번만 불리니까 같은 대상에게 데미지가 두 번 들어가지 않는다
	Object* target = other->GetOwner();
	if (IsDead() || target->IsDead())
		return;

	if (Enemy* enemy = dynamic_cast<Enemy*>(target))
	{
		enemy->TakeDamage(m_damage);
		return;
	}
	if (Tower* tower = dynamic_cast<Tower*>(target))
		tower->TakeDamage(m_damage);
}

void Explosion::Render(HDC hdc)
{
	// 처음 절반 동안 원이 커지고, 나머지 시간은 최대 크기로 유지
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
