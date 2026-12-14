#include "pch.h"
#include "SniperEnemy.h"
#include "SniperBullet.h"
#include "Rigidbody.h"
#include "Tower.h"
#include "SceneManager.h"

SniperEnemy::SniperEnemy()
{
	SetStats(L"SniperEnemy", { 32, 32 }, 2, 45.f, 5);
}

void SniperEnemy::Act(Vector2 dirToTarget)
{
	// 사거리 밖이면 부모처럼 타워로 다가가고, 조준은 처음부터 다시
	float dist = (m_target->GetPos() - GetPos()).Length();
	if (dist > m_range)
	{
		m_aimTimer = 0.f;
		Enemy::Act(dirToTarget);
		return;
	}

	// 사거리 안: 멈춰서 조준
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
	// 발사 궤적
	bool aiming = m_aimTimer >= m_fireInterval - m_aimLineTime;
	if (m_target != nullptr && aiming && !IsKnockback())
	{
		GDISelector pen(hdc, PenType::Red);
		Utils::DrawLine(hdc, GetPos(), m_target->GetPos());
	}
	Enemy::Render(hdc);
}
