#include "pch.h"
#include "TankEnemy.h"
#include "Rigidbody.h"

TankEnemy::TankEnemy()
{
	SetStats(L"TankEnemy", { 48, 48 }, 15, 35.f, 30);
	m_rb->SetMass(2.5f);
}
