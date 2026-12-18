#pragma once
#include "Object.h"

// 씬의 BackGround 레이어에 하나 두면, 다른 오브젝트보다 먼저 그려지면서 화면 전체를 흔든다
class CameraShake :
    public Object
{
public:
    static void Shake(float power, float time);
    static void Stop() { s_timer = 0.f; }
    void Update() override;
    void Render(HDC hdc) override;
private:
    static inline float s_power = 0.f;   // 흔들림 세기(픽셀)
    static inline float s_time = 0.f;
    static inline float s_timer = 0.f;
    Vector2 m_offset;
};
