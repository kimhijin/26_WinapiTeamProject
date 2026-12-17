#include "pch.h"
#include "BlackHole.h"
#include "CircleCollider.h"
#include "Enemy.h"

BlackHole::BlackHole()
{
	SetSize({ m_radius * 2.f, m_radius * 2.f });
	CircleCollider* collider = AddComponent<CircleCollider>();
	collider->SetTrigger(true);
}

void BlackHole::Update()
{
	m_timer += fDT;
	if (m_timer >= m_duration)
		Destroy();
}

// 충돌 검사는 물리 틱마다 하니까 데미지 타이밍도 물리 틱에서 정한다
void BlackHole::FixedUpdate(float dt)
{
	m_tickTimer += dt;
	m_tickNow = m_tickTimer >= m_tickInterval;
	if (m_tickNow)
		m_tickTimer -= m_tickInterval;
}

void BlackHole::OnCollisionStay(Collider* other)
{
	Enemy* enemy = dynamic_cast<Enemy*>(other->GetOwner());
	if (IsDead() || enemy == nullptr || enemy->IsDead())
		return;

	// 매 틱 중심 쪽으로 조금씩 넉백 -> 끌려 들어간다
	Vector2 dir = (GetPos() - enemy->GetPos()).Normalized();
	enemy->Knockback(dir * m_pullPower * FIXED_DT);
	if (m_tickNow)
		enemy->ApplyDamage(m_damage);
}

void BlackHole::Render(HDC hdc)
{
	{
		GDISelector pen(hdc, PenType::Red);
		GDISelector brush(hdc, BrushType::Hollow);
		Utils::DrawEllipse(hdc, GetPos(), GetSize());
	}
	HBRUSH brush = ::CreateSolidBrush(RGB(40, 0, 60));
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	Utils::DrawEllipse(hdc, GetPos(), { 24.f, 24.f });
	::SelectObject(hdc, oldBrush);
	::DeleteObject(brush);
}
