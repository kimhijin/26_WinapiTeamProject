#include "pch.h"
#include "Player.h"
#include "RopeRigidbody.h"
#include "CircleCollider.h"
#include "CollisionManager.h"
#include "GameSettings.h"
#include "SkillControl.h"
#include "Enemy.h"
#include "ResourceManager.h"
#include "KeyBind.h"
#include "SoundManager.h"

Player::Player()
{
	m_ropeRb = AddComponent<RopeRigidbody>();
	m_skillCtr = AddComponent<SkillControl>();
	AddComponent<CircleCollider>();

	m_ropeRb->SetUseGravity(true);
	m_ropeRb->SetBounce(0.7f);


	m_skillCtr->SetSkill(SkillType::Heavy, PLAYER_WEIGHT_COOLDOWN, PLAYER_WEIGHT_DURATION, RGB(255, 80, 0), RGB(255, 80, 5));
	m_skillCtr->SetSkill(SkillType::Dash, PLAYER_DASH_COOLDOWN, 0.f, RGB(0, 128, 0), RGB(0, 100, 0));
	m_skillCtr->SetSkill(SkillType::Rope, 1.f, PLAYER_ROPE_TIME, RGB(0, 150, 255), RGB(0, 100, 250));

	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Player");
}

void Player::Update()
{
	RopeControl();
	PlayerMove();

}


void Player::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());

	if (m_ropeRb->GetIsRoping())
		Utils::DrawLine(hdc, GetPos(), m_ropeRb->GetRopePos());
}

void Player::PlayerMove()
{
	Vector2 moveDir = { 0.f, 0.f };

	if (GET_KEY(KeyBind::GetBindKey(Action::Up)))
		moveDir.y -= m_speed;
	if (GET_KEY(KeyBind::GetBindKey(Action::Left)))
		moveDir.x -= m_speed;
	if (GET_KEY(KeyBind::GetBindKey(Action::Down)))
		moveDir.y += m_speed;
	if (GET_KEY(KeyBind::GetBindKey(Action::Right)))
		moveDir.x += m_speed;

	m_ropeRb->AddForce(moveDir * m_ropeRb->GetMass());

	if (GET_KEYDOWN(KeyBind::GetBindKey(Action::Dash)))
	{
		Vector2 dir = (Input::GetMousePos() - GetPos()).Normalized();
		if (dir.LengthSquared() > 0.f && m_skillCtr->TryUse(SkillType::Dash))
		{
			m_ropeRb->AddImpulse(dir * PLAYER_DASH_POWER * m_ropeRb->GetMass());
			GET_SINGLE(SoundManager)->Play("Dash", 1);
		}
	}

	if (GET_KEYDOWN(KeyBind::GetBindKey(Action::Heavy)) && m_skillCtr->TryUse(SkillType::Heavy))
		m_ropeRb->SetMass(PLAYER_WEIGHT_AMOUNT);
	if (m_skillCtr->IsEndSkill(SkillType::Heavy))
		m_ropeRb->SetMass(10.f);
	if (GET_KEYDOWN(KeyBind::GetBindKey(Action::Jump)) && m_ropeRb->IsGrounded())
		m_ropeRb->AddImpulse({ 0,-500.f * m_ropeRb->GetMass() } );
}

void Player::RopeControl()
{
	if (GET_KEYDOWN(KeyBind::GetBindKey(Action::Rope)))
	{
		Vector2 dir = (Input::GetMousePos() - GetPos()).Normalized();
		CastInfo towerInfo, enemyInfo;
		bool tower = GET_SINGLE(CollisionManager)
			->Raycast(GetPos(), dir, 1000, Layer::Obstacle, towerInfo);
		bool enemyCast = GET_SINGLE(CollisionManager)
			->Raycast(GetPos(), dir, 1000, Layer::Enemy, enemyInfo);

		// 둘 다 맞으면 가까운 쪽만 남긴다
		if (tower && enemyCast)
		{
			if (enemyInfo.length < towerInfo.length)
				tower = false;
			else
				enemyCast = false;
		}

		if (tower || enemyCast)
		{
			CastInfo& info = tower ? towerInfo : enemyInfo;
			Object* target = info.col->GetOwner();

			if (!m_skillCtr->TryUse(SkillType::Rope))
			{
				if (m_prevRopeTarget == target)
					return;
				m_skillCtr->ResetSkill(SkillType::Rope);
				m_skillCtr->TryUse(SkillType::Rope);
			}

			if (m_prevRopeTarget != nullptr)
				m_prevRopeTarget->RegisterDeadEvent(nullptr);

			m_prevRopeTarget = target;
			m_prevRopeTarget->RegisterDeadEvent([this]()
				{
					m_prevRopeTarget = nullptr;
					if (m_ropeTarget == nullptr)
						return;
					m_ropeTarget = nullptr;
					m_ropeRb->SetIsRoping(false);
					m_skillCtr->ResetSkill(SkillType::Rope);
				});

			if (tower)
			{
				m_ropeRb->SetRopePos(info.point);
			}
			else
			{
				m_ropeTarget = static_cast<Enemy*>(target);
				m_ropeTarget->Knockback({ 0,0 });
				m_ropeRb->SetRopePos(m_ropeTarget->GetPos());
			}
			m_ropeRb->SetRopeLength(info.length);
			m_ropeRb->SetIsRoping(true);

			GET_SINGLE(SoundManager)->Play("Rope", 1);
		}
	}	

	if (GET_KEYUP(KeyBind::GetBindKey(Action::Rope)))
	{
		m_ropeTarget = nullptr;
		if (!m_skillCtr->IsEndSkill(SkillType::Rope))
			m_skillCtr->ResetSkill(SkillType::Rope);
		m_ropeRb->SetIsRoping(false);
	}
	if (GET_KEY(KeyBind::GetBindKey(Action::Rope)) && m_skillCtr->IsEndSkill(SkillType::Rope))
		m_ropeRb->SetIsRoping(false);

	if (GET_KEY(KeyBind::GetBindKey(Action::Jump)) && !m_ropeRb->IsGrounded() && m_ropeRb->GetIsRoping())
		m_ropeRb->DecreaseRopeLength();

	if (m_ropeTarget != nullptr)
		m_ropeRb->SetRopePos(m_ropeTarget->GetPos());
}
void Player::OnCollisionEnter(Collider* other)
{
	Enemy* enemy = dynamic_cast<Enemy*>(other->GetOwner());
	if (enemy == nullptr || enemy->IsDead())
		return;

	Vector2 dir = (enemy->GetPos() - GetPos()).Normalized();

	Vector2 vel = m_ropeRb->GetVelocity();
	float approach = vel.Dot(dir);
	if (approach < PLAYER_HIT_MIN_SPEED)
		return;

	float myMass = m_ropeRb->GetMass();
	Rigidbody* enemyRb = enemy->GetComponent<Rigidbody>();
	float enemyMass = enemyRb->GetMass();
	float total = myMass + enemyMass;
	float e = PLAYER_HIT_BOUNCE;

	float enemySpeed = e * (myMass / total) * approach ;
	float playerSpeed = (enemyMass / total) * approach; 

	enemy->Knockback(dir * enemySpeed);
	m_ropeRb->SetVelocity(vel - dir * playerSpeed);

	if (approach >= PLAYER_HITSTOP_SPEED)
	{
		enemy->ApplyDamage(approach / PLAYER_HITSTOP_SPEED);
		Time::HitStop(0.05f);
	}
}
