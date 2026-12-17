#include "pch.h"
#include "Item.h"
#include "CircleCollider.h"
#include "SceneManager.h"
#include "Player.h"
#include "Tower.h"
#include "Enemy.h"
#include "BlackHole.h"
#include "Shockwave.h"

Item::Item()
{
	SetSize({ 16, 16 });
	CircleCollider* collider = AddComponent<CircleCollider>();
	collider->SetTrigger(true);
}

Item::~Item()
{
	// 시간 정지 중에 씬이 바뀌어도 적이 계속 멈춰 있지 않게
	if (m_active && m_type == ItemType::TimeStop)
		Enemy::Unfreeze();
}

void Item::Init(ItemType type, Tower* tower)
{
	m_type = type;
	m_tower = tower;
}

void Item::Update()
{
	if (!m_active)
	{
		m_lifeTime -= fDT;
		if (m_lifeTime <= 0.f)
			Destroy();
		return;
	}

	m_effectTimer -= fDT;
	if (m_effectTimer <= 0.f)
	{
		EndEffect();
		Destroy();
	}
}

void Item::OnCollisionEnter(Collider* other)
{
	if (m_active || IsDead())
		return;
	Player* player = dynamic_cast<Player*>(other->GetOwner());
	if (player == nullptr)
		return;
	Activate(player);
}

void Item::Activate(Player* player)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	switch (m_type)
	{
	case ItemType::Grow:
		// 콜라이더 반지름은 크기의 절반이라 크기를 키우면 판정도 커진다
		// shortcut: 효과 중에 플레이어가 삭제되면 m_player 가 사라진 객체를 가리킴, 플레이어가 죽는 기능이 생기면 확인
		m_player = player;
		player->SetSize(player->GetSize() * m_growScale);
		m_active = true;
		m_effectTimer = m_growTime;
		break;
	case ItemType::TimeStop:
		Enemy::Freeze();
		m_active = true;
		m_effectTimer = m_freezeTime;
		break;
	case ItemType::BlackHole:
		if (scene != nullptr)
			scene->AddObject<BlackHole>(Layer::Effect)->SetPos(GetPos());
		Destroy();
		break;
	case ItemType::Push:
		if (scene != nullptr && m_tower != nullptr)
			scene->AddObject<Shockwave>(Layer::Effect)->SetPos(m_tower->GetPos());
		Destroy();
		break;
	case ItemType::Heal:
		if (m_tower != nullptr)
			m_tower->Heal(m_healAmount);
		Destroy();
		break;
	}
}

void Item::EndEffect()
{
	if (m_type == ItemType::Grow)
		m_player->SetSize(m_player->GetSize() / m_growScale);
	else if (m_type == ItemType::TimeStop)
		Enemy::Unfreeze();
	m_active = false;
}

void Item::Render(HDC hdc)
{
	if (m_active)
		return;
	// 사라지기 2초 전부터 깜빡인다
	if (m_lifeTime < 2.f && (int)(m_lifeTime * 10.f) % 2 == 0)
		return;

	static const COLORREF colors[] = { RGB(0, 170, 0), RGB(0, 120, 255), RGB(120, 0, 160), RGB(255, 140, 0), RGB(230, 0, 90) };
	static const wchar_t* labels[] = { L"G", L"T", L"B", L"P", L"H" };
	int i = (int)m_type;
	Utils::FillColorRect(hdc, GetPos(), GetSize(), colors[i]);
	Utils::DrawTextColorBox(hdc, GetPos(), GetSize(), labels[i], RGB(255, 255, 255));
}
