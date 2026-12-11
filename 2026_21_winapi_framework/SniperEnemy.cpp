#include "pch.h"
#include "SniperEnemy.h"
#include "SniperBullet.h"
#include "Rigidbody.h"
#include "Tower.h"
#include "SceneManager.h"

SniperEnemy::SniperEnemy()
{
	SetStats(L"SniperEnemy", { 32, 32 }, 2, 0.f, 5);
}

void SniperEnemy::Act(Vector2 dirToTarget)
{
	// 제자리에서 조준만 한다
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
	// 발사 직전에는 타워까지 빨간 조준선을 그려서 미리 알려 준다
	bool aiming = m_aimTimer >= m_fireInterval - m_aimLineTime;
	if (m_target != nullptr && aiming && !IsKnockback())
	{
		GDISelector pen(hdc, PenType::Red);
		Utils::DrawLine(hdc, GetPos(), m_target->GetPos());
	}
	Enemy::Render(hdc);
}
