#include"pch.h"
#include "Obstacle.h"
#include "BoxCollider.h"
#include "Rigidbody.h"

Obstacle::Obstacle()
{
	AddComponent<BoxCollider>();
	Rigidbody* rb = AddComponent<Rigidbody>();
	rb->SetIsKinematic(true);
}

void Obstacle::Update()
{
}

void Obstacle::Render(HDC hdc)
{
	Utils::DrawRect(hdc, GetPos(), GetSize());
}
