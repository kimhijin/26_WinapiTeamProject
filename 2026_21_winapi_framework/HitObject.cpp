#include "pch.h"
#include "HitObject.h"
#include "Rigidbody.h"
#include "CircleCollider.h"


HitObject::HitObject()
{
	m_rb = AddComponent<Rigidbody>();
	AddComponent<CircleCollider>();
	m_rb->SetUseGravity(false);
	m_rb->SetBounce(0.5f);
}

void HitObject::Update()
{
}

void HitObject::Render(HDC hdc)
{
	Utils::DrawRect(hdc, GetPos(), GetSize());
}

void HitObject::ApplyDamage(int damage)
{
	
}
