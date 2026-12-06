#include "pch.h"
#include "Enemy.h"
#include "Rigidbody.h"
#include "Tower.h"
#include "CircleCollider.h"
#include "ResourceManager.h"

Enemy::Enemy()
{
	SetSize({ 32, 32 });
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Enemy");
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(false);
	m_rb->SetAirDrag(0.f);

	CircleCollider* collider = AddComponent<CircleCollider>(10.f);
	collider->SetTrigger(true);
}

void Enemy::Update()
{
	if (m_target == nullptr)
	{
		m_rb->SetVelocity({});
		return;
	}

	Vector2 toTarget = m_target->GetPos() - GetPos();
	Vector2 dir = toTarget.Normalized();
	m_rb->SetVelocity(dir * m_speed);

	if (dir.x > 0.1f)
		m_flipX = false;
	else if (dir.x < -0.1f)
		m_flipX = true;
}

void Enemy::OnCollisionEnter(Collider* other)
{
	Tower* tower = dynamic_cast<Tower*>(other->GetOwner());
	if (tower == nullptr || IsDead())
		return;
	tower->TakeDamage(m_damage);
	Destroy();
}

void Enemy::TakeDamage(int damage)
{
	m_hp -= damage;
	if (m_hp <= 0)
		Destroy();
}

void Enemy::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize(), m_flipX);

	// Ã¼·Â¹Ù
	Vector2 size = GetSize();
	Vector2 barSize = { size.x, 3.f };
	Vector2 barPos = { GetPos().x, GetPos().y - size.y / 2.f - 5.f };
	float ratio = std::max((float)m_hp / (float)m_maxHp, 0.f);
	Vector2 fillSize = { barSize.x * ratio, barSize.y };
	Vector2 fillPos = { barPos.x - (barSize.x - fillSize.x) / 2.f, barPos.y };
	Utils::DrawAlpha(hdc, barPos, barSize, RGB(60, 60, 60), 255);
	Utils::DrawAlpha(hdc, fillPos, fillSize, RGB(220, 0, 0), 255);
}
