#pragma once
#include "Object.h"
class Tower;

// 타워가 부서지면 게임을 멈추고 GAME OVER 화면과 버튼을 띄운다
class GameOver :
    public Object
{
public:
    GameOver();
    ~GameOver() override;
    void Update() override;
    void Render(HDC hdc) override;
public:
    void SetTower(Tower* tower) { m_tower = tower; }
private:
    void Show();
private:
    Tower* m_tower = nullptr;
    bool m_shown = false;
    HFONT m_titleFont = nullptr;
    BYTE m_dimAlpha = 160;   // 뒤 화면을 어둡게 덮는 정도 (0~255)
};
