#include "pch.h"
#include "Enemy.h"
#include "Rigidbody.h"
#include "Tower.h"
#include "CircleCollider.h"
#include "ResourceManager.h"
#include "HealthModule.h"

namespace
{
	constexpr float KNOCKBACK_TIME = 0.4f;	// 밀려나는 동안 스스로 못 움직이는 시간
	constexpr float KNOCKBACK_DECAY = 5.f;	// 밀려난 속도가 줄어드는 빠르기
}

Enemy::Enemy()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(false);
	m_rb->SetAirDrag(0.f);

	// 반지름을 안 주면(0) 오브젝트 크기의 절반을 쓴다 -> 종류마다 크기가 달라도 자동으로 맞춰짐
	CircleCollider* collider = AddComponent<CircleCollider>();
	collider->SetTrigger(true);

	m_health = AddComponent<HealthModule>();
	m_health->SetDeadEvent([this]() { Destroy(); });

	// 기본 적 능력치. 자식 클래스는 자기 생성자에서 SetStats 로 덮어쓴다
	SetStats(L"Enemy", { 32, 32 }, 3, 60.f, 10);
}

void Enemy::SetStats(const wstring& texKey, Vector2 size, int maxHp, float speed, int damage)
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(texKey);
	SetSize(size);
	m_health->SetMaxHp(maxHp);
	m_speed = speed;
	m_damage = damage;
}

void Enemy::Update()
{
	if (m_knockbackTimer > 0.f)
	{
		m_knockbackTimer -= fDT;
		m_rb->SetVelocity(m_rb->GetVelocity() * std::exp(-KNOCKBACK_DECAY * fDT));
		return;
	}

	if (m_target == nullptr)
	{
		m_rb->SetVelocity({});
		return;
	}

	Vector2 dir = (m_target->GetPos() - GetPos()).Normalized();
	if (dir.x > 0.1f)
		m_flipX = false;
	else if (dir.x < -0.1f)
		m_flipX = true;

	Act(dir);
}

void Enemy::Act(Vector2 dirToTarget)
{
	m_rb->SetVelocity(dirToTarget * m_speed);
}

void Enemy::Knockback(Vector2 velocity)
{
	m_rb->SetVelocity(velocity);
	m_knockbackTimer = KNOCKBACK_TIME;
}

void Enemy::OnCollisionEnter(Collider* other)
{
	if (IsDead())
		return;
	Tower* tower = dynamic_cast<Tower*>(other->GetOwner());
	if (tower == nullptr)
		return;
	OnReachTower(tower);
}

void Enemy::OnReachTower(Tower* tower)
{
	tower->TakeDamage(m_damage);
	Destroy();
}

void Enemy::ApplyDamage(int damage)
{
	if (IsDead())
		return;
	m_health->ApplyDamage(damage);
}

void Enemy::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize(), m_flipX);
	DrawHpBar(hdc);
}

void Enemy::DrawHpBar(HDC hdc)
{
	Vector2 size = GetSize();
	Vector2 barSize = { size.x, 3.f };
	Vector2 barPos = { GetPos().x, GetPos().y - size.y / 2.f - 5.f };
	float ratio = (float)m_health->GetCurHp() / (float)m_health->GetMaxHp();
	Vector2 fillSize = { barSize.x * ratio, barSize.y };
	Vector2 fillPos = { barPos.x - (barSize.x - fillSize.x) / 2.f, barPos.y };
	Utils::FillColorRect(hdc, barPos, barSize, RGB(60, 60, 60));
	Utils::FillColorRect(hdc, fillPos, fillSize, RGB(220, 0, 0));
}
