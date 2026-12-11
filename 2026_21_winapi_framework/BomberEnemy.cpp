#include "pch.h"
#include "BomberEnemy.h"
#include "Explosion.h"
#include "Rigidbody.h"
#include "SceneManager.h"

BomberEnemy::BomberEnemy()
{
	// damage = 폭발 데미지
	SetStats(L"BomberEnemy", { 32, 32 }, 3, 70.f, 15);
}

void BomberEnemy::Update()
{
	Enemy::Update();   // 넉백, 추적 같은 공통 처리는 부모에게 맡긴다

	if (!m_armed || IsDead())
		return;
	m_fuseTimer -= fDT;
	if (m_fuseTimer <= 0.f)
		Explode();
}

void BomberEnemy::Knockback(Vector2 velocity)
{
	Enemy::Knockback(velocity);
	// 처음 밀쳐졌을 때만 점화 (이미 점화됐으면 타이머를 다시 늘리지 않음)
	if (!m_armed)
	{
		m_armed = true;
		m_fuseTimer = m_fuseTime;
	}
}

void BomberEnemy::Act(Vector2 dirToTarget)
{
	// 점화되면 더 이상 타워로 가지 않고 그 자리에서 터질 때까지 기다린다
	if (m_armed)
	{
		m_rb->SetVelocity({});
		return;
	}
	Enemy::Act(dirToTarget);
}

void BomberEnemy::OnReachTower(Tower* tower)
{
	// 타워에 닿으면 바로 폭발. 타워 데미지도 폭발이 준다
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
	Destroy();
}

void BomberEnemy::Render(HDC hdc)
{
	if (!m_armed)
	{
		Enemy::Render(hdc);
		return;
	}

	// 점화 상태: 폭발 범위를 빨간 원으로 보여 주고, 0.1초마다 깜빡인다
	{
		GDISelector pen(hdc, PenType::Red);
		GDISelector brush(hdc, BrushType::Hollow);
		Utils::DrawEllipse(hdc, GetPos(), { m_explosionRadius * 2.f, m_explosionRadius * 2.f });
	}
	bool visible = (int)(m_fuseTimer * 10.f) % 2 == 0;
	if (visible)
		Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize(), m_flipX);
	DrawHpBar(hdc);
}
