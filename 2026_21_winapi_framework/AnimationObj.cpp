#include "pch.h"
#include "AnimationObj.h"
#include "Animator.h"

AnimationObj::AnimationObj()
{
	m_anim = AddComponent<Animator>();
}

void AnimationObj::Init(const wstring& texKey, Vector2 frameSize, int count, float frameTime, bool loop)
{
	Animation* ani = m_anim->AddAnimation(texKey, texKey, { 0, 0 }, frameSize, { frameSize.x, 0 },
		count, frameTime, loop);

	if (!loop)
		ani->SetEndEvent([this]() { Destroy(); });

	SetSize(frameSize);
	m_anim->Play(texKey);
}
