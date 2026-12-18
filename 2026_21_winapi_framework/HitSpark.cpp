#include "pch.h"
#include "HitSpark.h"
#include "Animator.h"

HitSpark::HitSpark()
{
	m_anim = AddComponent<Animator>();
	Animation* ani = m_anim->AddAnimation(L"HitSpark", L"HitSpark", { 0, 0 }, { 32, 32 }, { 32, 0 }, 4, m_frameTime, false);
	ani->SetEndEvent([this]() { Destroy(); });
	m_anim->Play(L"HitSpark");
	SetSize(m_anim->GetFrameSize() * m_scale);
}
