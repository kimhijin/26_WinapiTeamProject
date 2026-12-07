#include "pch.h"
#include "Player.h"
#include "RopeRigidbody.h"
#include "CircleCollider.h"
#include "CollisionManager.h"

Player::Player()
{
	m_ropeRb = AddComponent<RopeRigidbody>();
	AddComponent<CircleCollider>();
	m_ropeRb->SetUseGravity(true);

}

void Player::Update()
{
	Vector2 moveDir = { 0.f, 0.f };
	if (GET_KEY(Key::W))
	{
		moveDir.y -= m_speed;
		m_lastDir = moveDir;
	}
	if (GET_KEY(Key::A))
	{
		moveDir.x -= m_speed;
		m_lastDir = moveDir;
	}
	if (GET_KEY(Key::S))
	{
		moveDir.y += m_speed;
		m_lastDir = moveDir;
	}
	if (GET_KEY(Key::D))
	{
		moveDir.x += m_speed;
		m_lastDir = moveDir;
	}

	m_ropeRb->AddForce(moveDir);

	if (GET_KEYDOWN(Key::LSHIFT) && m_dashCooldown <= m_dsTimer)
	{
		m_dsTimer = 0.f;
		m_ropeRb->AddImpulse(m_lastDir * 50);
	}
	if (GET_KEYDOWN(Key::SPACE) && m_ropeRb->IsGrounded())
 		m_ropeRb->AddImpulse({ 0,-500.f });

	if (GET_KEYDOWN(Key::LBUTTON) )
	{

		Vector2 mousePos = Input::GetMousePos();
		float length = (mousePos - GetPos()).Length();
		Vector2 direction = mousePos - GetPos();
		CastInfo info;

		bool canCast = GET_SINGLE(CollisionManager)
			->Raycast(GetPos(), direction.Normalized(), length, Layer::Obstacle, info);
		
		if (canCast)
		{
			m_ropeRb->SetRopePos(info.point);
			m_ropeRb->SetRopeLength(info.length);
			m_ropeRb->SetIsRoping(true);
		}
	}
	if (GET_KEYUP(Key::LBUTTON))
		m_ropeRb->SetIsRoping(false);

	m_dsTimer += fDT;
}

void Player::Render(HDC hdc)
{
	Utils::DrawEllipse(hdc, GetPos(), GetSize());

	if (m_ropeRb->GetIsRoping())
		Utils::DrawLine(hdc, GetPos(), m_ropeRb->GetRopePos());
}
