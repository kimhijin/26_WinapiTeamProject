#pragma once
#include "Object.h"
// 폭발 이펙트 겸 공격 판정.
// 생성되면 범위 안의 타워와 적에게 한 번씩 데미지를 주고, 잠깐 그려진 뒤 사라진다.
class Explosion :
    public Object
{
public:
    Explosion();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
public:
    void Init(float radius, int damage);
private:
    int m_damage = 10;
    float m_duration = 0.3f;   // 화면에 남아 있는 시간
    float m_timer = 0.f;
};
