#pragma once
#include "Object.h"
class Player;
class Tower;
enum class ItemType
{
    Grow,       // 플레이어 콜라이더 커지기
    TimeStop,   // 시간 멈추기
    BlackHole,  // 블랙홀
    Push,       // 타워 기준으로 적 밀치기
    Heal,       // 타워 체력 회복
    END
};
// 적이 죽을 때 떨어지는 아이템. 플레이어가 닿으면 효과가 발동된다.
// 지속 효과(Grow, TimeStop)는 먹은 뒤 안 보이는 채로 남아 있다가 시간이 끝나면 되돌린다.
class Item :
    public Object
{
public:
    Item();
    ~Item() override;
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionEnter(Collider* other) override;
public:
    void Init(ItemType type, Tower* tower);
private:
    void Activate(Player* player);
    void EndEffect();
private:
    ItemType m_type = ItemType::Grow;
    Tower* m_tower = nullptr;
    Player* m_player = nullptr;
    bool m_active = false;      // 먹어서 효과가 진행 중인가
    float m_lifeTime = 8.f;     // 바닥에 남아 있는 시간
    float m_effectTimer = 0.f;
    float m_growScale = 1.5f;
    float m_growTime = 5.f;
    float m_freezeTime = 4.f;
    int m_healAmount = 50;
};
