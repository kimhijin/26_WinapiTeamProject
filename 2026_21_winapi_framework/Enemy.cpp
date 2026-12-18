#include "pch.h"
#include "Enemy.h"
#include "Rigidbody.h"
#include "Tower.h"
#include "CircleCollider.h"
#include "ResourceManager.h"
#include "HealthModule.h"
#include "SceneManager.h"
#include "Item.h"
#include "DamageBlock.h"
#include "WindowBump.h"
#include "CameraShake.h"
#include "HitSpark.h"

Enemy::Enemy()
{
	m_rb = AddComponent<Rigidbody>();
	m_rb->SetUseGravity(false);
	m_rb->SetAirDrag(0.f);

	CircleCollider* collider = AddComponent<CircleCollider>();
	collider->SetTrigger(true);

	m_health = AddComponent<HealthModule>();
	m_health->SetDeadEvent([this]() { DropItem(); Destroy(); });

	SetStats(L"Enemy", { 32, 32 }, 3, 60.f, 20);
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
	if (m_hitFlashTimer > 0.f)
		m_hitFlashTimer -= fDT;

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
	// 원래 속도는 지우고 새로 튕긴다 (안 지우면 벽에 반사돼도 밖으로 날아가던 속도가 남음)
	m_rb->SetVelocity({});
	m_rb->AddImpulse(impulse);
	m_rb->SetAirDrag(m_knockbackDrag);
	m_knockbackTimer = m_knockbackTime;
}

void Enemy::OnCollisionEnter(Collider* other)
{
	if (IsDead())
		return;

	// 적 레이어가 앞이라 DamageBlock 이 튕겨내기 전 속도를 읽는다. 튕기는 조건은 DamageBlock 과 같음
	if (dynamic_cast<DamageBlock*>(other->GetOwner()) != nullptr)
	{
		Vector2 normal = other->GetNormal(GetPos());	// 벽 -> 적 방향
		float impact = -m_rb->GetVelocity().Dot(normal);
		if (IsKnockback() && impact > 0.f)
		{
			WindowBump::Bump(-normal, m_wallBump);
			CameraShake::Shake(m_wallShakePower, m_wallShakeTime);
		}
		return;
	}

	Tower* tower = dynamic_cast<Tower*>(other->GetOwner());
	if (tower == nullptr)
		return;
	OnReachTower(tower);
}

void Enemy::OnReachTower(Tower* tower)
{
	tower->ApplyDamage(m_damage);
	Destroy();
}

void Enemy::ApplyDamage(int damage)
{
	if (IsDead())
		return;
	m_health->ApplyDamage(damage);
	m_hitFlashTimer = m_hitFlashTime;

	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene != nullptr)
		scene->AddObject<HitSpark>(Layer::Effect)->SetPos(GetPos());
}

void Enemy::Render(HDC hdc)
{
	DrawBody(hdc);
	DrawHpBar(hdc);
}

void Enemy::DrawBody(HDC hdc)
{
	if (m_hitFlashTimer <= 0.f)
	{
		Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize(), m_flipX);
		return;
	}

	// 텍스처 마스크(그림 있는 곳 = 1)를 써서 그림 모양만 m_hitFlashColor 로 칠한다
	RECT rt = Utils::MakeRect(GetPos(), GetSize());
	int w = rt.right - rt.left;
	int h = rt.bottom - rt.top;
	HDC maskDC = ::CreateCompatibleDC(hdc);
	HBITMAP oldMask = (HBITMAP)::SelectObject(maskDC, m_tex->GetMask());
	HBRUSH brush = ::CreateSolidBrush(m_hitFlashColor);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	COLORREF oldBk = ::SetBkColor(hdc, RGB(255, 255, 255));
	COLORREF oldText = ::SetTextColor(hdc, RGB(0, 0, 0));
	int oldMode = ::SetStretchBltMode(hdc, COLORONCOLOR);

	// 0x00E20746: 마스크가 1인 곳은 브러시 색, 0인 곳은 원래 화면 그대로
	// 마스크는 안 뒤집힌 원본이라 flipX 면 너비를 음수로 줘서 거울로 그린다
	int x = m_flipX ? rt.right - 1 : rt.left;
	int drawW = m_flipX ? -w : w;
	::StretchBlt(hdc, x, rt.top, drawW, h, maskDC, 0, 0, m_tex->GetWidth(), m_tex->GetHeight(), 0x00E20746);

	::SetStretchBltMode(hdc, oldMode);
	::SetTextColor(hdc, oldText);
	::SetBkColor(hdc, oldBk);
	::SelectObject(hdc, oldBrush);
	::DeleteObject(brush);
	::SelectObject(maskDC, oldMask);
	::DeleteDC(maskDC);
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
