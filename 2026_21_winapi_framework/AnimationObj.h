#pragma once
#include "Object.h"
class Animator;

// 설정한 텍스처의 애니메이션만 보여주는 오브젝트
class AnimationObj :
    public Object
{
public:
    AnimationObj();
    void Init(const wstring& texKey, Vector2 frameSize, int count, float frameTime, bool loop = true);
private:
    Animator* m_anim = nullptr;
};
