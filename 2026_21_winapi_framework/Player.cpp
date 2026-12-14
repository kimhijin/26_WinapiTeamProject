#include "pch.h"
#include "Player.h"
#include "RopeRigidbody.h"
#include "CircleCollider.h"
#include "CollisionManager.h"
#include "GameSettings.h"
#include "SkillControl.h"

Player::Player()
{
	m_ropeRb = AddComponent<RopeRigidbody>();
	m_skillCtr = AddComponent<SkillControl>();
	AddComponent<CircleCollider>();

	m_ropeRb->SetUseGravity(true);
	m_ropeRb->SetBounce(0.7f);


	m_skillCtr->SetSkill(SkillType::Heavy, PLAYER_WEIGHT_COOLDOWN, PLAYER_WEIGHT_DURATION, RGB(255, 80, 0), RGB(255, 80, 5));
	m_skillCtr->SetSkill(SkillType::Dash, PLAYER_DASH_COOLDOWN, 0.f, RGB(0, 150, 255), RGB(0, 150, 250));
}

void Player::Update()
{
	
	PlayerMove();
	RopeControl();

}


void Player::Render(HDC hdc)
{
	Utils::DrawEllipse(hdc, GetPos(), GetSize());

	if (m_ropeRb->GetIsRoping())
		Utils::DrawLine(hdc, GetPos(), m_ropeRb->GetRopePos());
}

void Player::PlayerMove()
{
	Vector2 moveDir = { 0.f, 0.f };

	if (GET_KEY(Key::W))
		moveDir.y -= m_speed;
	if (GET_KEY(Key::A))
		moveDir.x -= m_speed;
	if (GET_KEY(Key::S))
		moveDir.y += m_speed;
	if (GET_KEY(Key::D))
		moveDir.x += m_speed;

	m_ropeRb->AddForce(moveDir * m_ropeRb->GetMass());

	if (GET_KEYDOWN(Key::RBUTTON))
	{
		Vector2 dir = (Input::GetMousePos() - GetPos()).Normalized();
		if (dir.LengthSquared() > 0.f && m_skillCtr->TryUse(SkillType::Dash))
			m_ropeRb->AddImpulse(dir * PLAYER_DASH_POWER);
	}

	if (GET_KEYDOWN(Key::LSHIFT) && m_skillCtr->TryUse(SkillType::Heavy))
		m_ropeRb->SetMass(PLAYER_WEIGHT_AMOUNT);
	if (m_skillCtr->IsEndSkill(SkillType::Heavy))
		m_ropeRb->SetMass(1.f);
	if (GET_KEYDOWN(Key::SPACE) && m_ropeRb->IsGrounded())
		m_ropeRb->AddImpulse({ 0,-500.f * m_ropeRb->GetMass() } );
}

void Player::RopeControl()
{
	if (GET_KEYDOWN(Key::LBUTTON))
	{

		Vector2 mousePos = Input::GetMousePos();
		float length = (mousePos - GetPos()).Length();
		Vector2 direction = mousePos - GetPos();
		CastInfo info;

		bool canCast = GET_SINGLE(CollisionManager)
			->Raycast(GetPos(), direction.Normalized(), length, Layer::Obstacle, info);

		if (canCast)
		{
			m_ropeTargetInfo = &info;
			m_ropeRb->SetRopePos(info.point);
			m_ropeRb->SetRopeLength(info.length);
			m_ropeRb->SetIsRoping(true);
		}
	}
	if (GET_KEYUP(Key::LBUTTON))
		m_ropeRb->SetIsRoping(false);

	if (GET_KEY(Key::SPACE) && !m_ropeRb->IsGrounded() && m_ropeRb->GetIsRoping())
		m_ropeRb->DecreaseRopeLength();
}
