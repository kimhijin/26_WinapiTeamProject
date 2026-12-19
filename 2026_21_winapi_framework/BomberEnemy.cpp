#include "pch.h"
#include "BomberEnemy.h"
#include "Explosion.h"
#include "Rigidbody.h"
#include "SceneManager.h"
#include "CameraShake.h"
#include "SoundManager.h"

BomberEnemy::BomberEnemy()
{
	SetStats(L"BomberEnemy", { 32, 32 }, 3, 70.f, 15);
}

void BomberEnemy::Update()
{
	Enemy::Update();

	if (!m_armed || IsDead() || IsFrozen())
		return;
	m_fuseTimer -= fDT;
	if (m_fuseTimer <= 0.f)
		Explode();
}

void BomberEnemy::Knockback(Vector2 impulse)
{
	Enemy::Knockback(impulse);
	// 처음 밀쳐졌을 때만 점화
	if (!m_armed)
	{
		m_armed = true;
		m_fuseTimer = m_fuseTime;
	}
}

void BomberEnemy::Act(Vector2 dirToTarget)
{
	if (m_armed)
	{
		m_rb->SetVelocity({});
		return;
	}
	Enemy::Act(dirToTarget);
}

void BomberEnemy::OnReachTower(Tower* tower)
{
	Explode();
}

void BomberEnemy::Explode()
{
	if (IsDead())
		return;

	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene != nullptr)
	{
		Explosion* explosion = scene->AddObject<Explosion>(Layer::Effect);
		explosion->SetPos(GetPos());
		explosion->Init(m_explosionRadius, m_damage);
	}
	CameraShake::Shake(m_explodeShakePower, m_explodeShakeTime);
	GET_SINGLE(SoundManager)->Play("BomberExplode", m_explodeSoundVolume);
	Destroy();
}

void BomberEnemy::Render(HDC hdc)
{
	if (!m_armed)
	{
		Enemy::Render(hdc);
		return;
	}

	// 점화 상태
	{
		GDISelector pen(hdc, PenType::Red);
		GDISelector brush(hdc, BrushType::Hollow);
		Utils::DrawEllipse(hdc, GetPos(), { m_explosionRadius * 2.f, m_explosionRadius * 2.f });
	}
	bool visible = (int)(m_fuseTimer * 10.f) % 2 == 0;
	if (visible)
		DrawBody(hdc);
	DrawHpBar(hdc);
}
