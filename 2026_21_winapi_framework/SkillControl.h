#pragma once
#include "Component.h"
#include <map>

struct SkillInfo
{
    float cooldown = 0.f;   
	float usingCooldown = 0.f;
    float timer = 0.f;   
	float usingTimer = 0.f;
	COLORREF cColor = RGB(0, 0, 0);
	COLORREF useColor = RGB(0, 0, 0);
	bool isUsing = false;
};


class SkillControl : public Component
{
public:
	void Update() override;           // ÄðÅ¸ÀÓ °¨¼Ò
	void Render(HDC hdc) override;
public:
	void SetSkill(SkillType s, float cooldown,float usingCooldown, COLORREF color, COLORREF useColor);
	void ResetSkill(SkillType s);
	bool TryUse(SkillType s);
	bool CanUse(SkillType s);
	bool IsEndSkill(SkillType s);
private:
	void DrawRing(HDC hdc, Vector2 center, float radius, float ratio,
		COLORREF color, int width, bool reverse);
private:
	std::map<SkillType, SkillInfo> m_skillMap;
	float m_ringGap = 1.f;    
	int   m_ringWidth = 3;   
};

