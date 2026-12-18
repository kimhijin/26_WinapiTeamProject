#include "pch.h"
#include "Shockwave.h"
#include "CircleCollider.h"
#include "Enemy.h"

Shockwave::Shockwave()
{
	SetSize({ m_radius * 2.f, m_radius * 2.f });
	CircleCollider* collider = AddComponent<CircleCollider>();
	collider->SetTrigger(true);
}

void Shockwave::Update()
{
	m_timer += fDT;
	if (m_timer >= m_duration)
		Destroy();
}

void Shockwave::OnCollisionEnter(Collider* other)
{
	Enemy* enemy = dynamic_cast<Enemy*>(other->GetOwner());
	if (IsDead() || enemy == nullptr || enemy->IsDead())
		return;
	Vector2 dir = (enemy->GetPos() - GetPos()).Normalized();
	enemy->Knockback(dir * m_power);
}

void Shockwave::Render(HDC hdc)
{
	// 퍼져 나가는 고리
	float t = std::min(m_timer / m_duration, 1.f);
	GDISelector pen(hdc, PenType::Green);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawEllipse(hdc, GetPos(), GetSize() * t);
}
