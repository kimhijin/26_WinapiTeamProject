#pragma once
#include "Object.h"

// 적이 벽에 부딪히면 실제 윈도우 창의 그 쪽 변을 늘렸다가 천천히 원래대로 줄인다
class WindowBump :
    public Object
{
public:
    // 한 변이 최대로 늘어나는 양 (화면 픽셀). Core 가 백버퍼 여유분을 잡을 때도 써서 static
    static inline const float MAX_BUMP = 120.f;
    // 지금 창이 실제로 늘어나 있는 양 (left/top/right/bottom = 각 변, 화면 픽셀)
    // Core(그리기), Bounds(벽), Input(마우스)이 읽는다
    static const RECT& GetBump() { return s_applied; }
public:
    ~WindowBump() override;
    // wallDir: 늘릴 방향 (왼쪽 벽이면 {-1, 0})
    static void Bump(Vector2 wallDir, float amount);
    void Update() override;
private:
    void Apply();
private:
    // 각 변이 바깥으로 늘어난 양 (화면 픽셀)
    static inline float s_left = 0.f;
    static inline float s_right = 0.f;
    static inline float s_top = 0.f;
    static inline float s_bottom = 0.f;
    static inline bool s_justBumped = false;   // 이번 프레임에 새로 부딪혔나
    static inline RECT s_applied = {};         // 창에 실제로 적용된 양
    float m_holdTime = 3.f;     // 늘어난 채로 기다리는 시간
    float m_holdTimer = 0.f;
    float m_returnSpeed = 4.f;   // 줄어드는 속도 (lerp)
    RECT m_baseRect = {};        // 늘어나기 전 창 위치/크기
    bool m_bumping = false;
};
