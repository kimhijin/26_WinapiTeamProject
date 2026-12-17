#include "pch.h"
#include "Enemy.h"
#include "Rigidbody.h"
#include "Tower.h"
#include "CircleCollider.h"
#include "ResourceManager.h"
#include "HealthModule.h"
#include "SceneManager.h"
#include "Item.h"

Enemy::Enemy()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(false);
	m_rb->SetAirDrag(0.f);

	CircleCollider* collider = AddComponent<CircleCollider>();
	collider->SetTrigger(true);

	m_health = AddComponent<HealthModule>();
	m_health->SetDeadEvent([this]() { DropItem(); Destroy(); });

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
	if (m_knockbackTimer > 0)
	{
		m_knockbackTimer -= fDT;
		if (m_knockbackTimer <= 0.f)
			m_rb->SetAirDrag(0.f);
		return;
	}

	// 시간 정지 중에는 이동/공격만 멈춘다 (넉백은 위에서 처리)
	if (IsFrozen())
	{
		m_rb->SetVelocity({});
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

void Enemy::Knockback(Vector2 impulse)
{
	m_rb->AddImpulse(impulse);
	m_rb->SetAirDrag(m_knockbackDrag);
	m_knockbackTimer = m_knockbackTime;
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

void Enemy::DropItem()
{
	if (rand() % 100 >= m_dropChance)
		return;
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return;

	Item* item = scene->AddObject<Item>(Layer::Effect);
	item->SetPos(GetPos());
	item->Init((ItemType)(rand() % (int)ItemType::END), m_target);
}
