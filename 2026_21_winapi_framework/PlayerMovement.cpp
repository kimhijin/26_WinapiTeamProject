#include "pch.h"
#include "PlayerMovement.h"
#include "Rigidbody.h"


void PlayerMovement::FixedUpdate(float dt)
{
    // 1. Rigidbody에서 현재 속도를 가져온다.
    Vector2 velocity = m_rb->GetVelocity();

    // 2. 플레이어 입력 처리
    // velocity에 이동 관련 변화를 반영한다.

    // 3. 로프 물리 처리
    // 로프 길이를 초과하는 위치와 속도를 보정한다.

    // 4. 최종 속도를 Rigidbody에 전달한다.
    m_rb->SetVelocity(velocity);
}
