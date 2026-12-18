#include "pch.h"
#include "SniperEnemy.h"
#include "SniperBullet.h"
#include "Rigidbody.h"
#include "Tower.h"
#include "SceneManager.h"

SniperEnemy::SniperEnemy()
{
	SetStats(L"SniperEnemy", { 32, 32 }, 2, 45.f, 10);
}

void SniperEnemy::Act(Vector2 dirToTarget)
{
	float dist = (m_target->GetPos() - GetPos()).Length();
	if (dist > m_range)
	{
		m_aimTimer = 0.f;
		Enemy::Act(dirToTarget);
		return;
	}

	m_rb->SetVelocity({});

	m_aimTimer += fDT;
	if (m_aimTimer >= m_fireInterval)
	{
		m_aimTimer -= m_fireInterval;
		Fire(dirToTarget);
	}
}

void SniperEnemy::Fire(Vector2 dir)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return;

	SniperBullet* bullet = scene->AddObject<SniperBullet>(Layer::EnemyBullet);
	bullet->SetPos(GetPos());
	bullet->Init(dir * m_bulletSpeed, m_damage);
}

void SniperEnemy::Render(HDC hdc)
{
	// ¹ß»ç ±ËÀû
	bool aiming = m_aimTimer >= m_fireInterval - m_aimLineTime;
	if (m_target != nullptr && aiming && !IsKnockback())
	{
		GDISelector pen(hdc, PenType::Red);
		Utils::DrawLine(hdc, GetPos(), m_target->GetPos());
	}
	Enemy::Render(hdc);
}
