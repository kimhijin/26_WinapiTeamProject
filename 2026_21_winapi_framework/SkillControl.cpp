#include "pch.h"
#include "SkillControl.h"
#include "Object.h"

void SkillControl::Update()
{
	for (auto& [type, info] : m_skillMap)
	{
		if (info.isUsing)
		    info.usingTimer = std::max(info.usingTimer - fDT, 0.f);
        info.timer = std::max(info.timer - fDT, 0.f);

        if (info.usingTimer <= 0)
            info.isUsing = false;
	}
}

void SkillControl::Render(HDC hdc)
{
    Object* owner = GetOwner();
    Vector2 center = owner->GetPos();
    float bodyRadius = owner->GetSize().x / 2.f;

    for (auto& [type, info] : m_skillMap)
    {
        float r = bodyRadius + m_ringGap - (BYTE)type * (m_ringWidth + m_ringGap) + m_ringWidth / 2.f;

        if (!IsEndSkill(type))
        {
            float ratio = info.usingTimer / info.usingCooldown;
            DrawRing(hdc, center, r, ratio, info.useColor, m_ringWidth, true);
        }
        else if (info.timer > 0.f && info.cooldown > 0.f)
        {
            float ratio = 1.f - info.timer / info.cooldown;
            DrawRing(hdc, center, r, ratio, info.cColor, m_ringWidth, false);
        }
        else
        {
            DrawRing(hdc, center, r, 1.f, info.cColor, m_ringWidth, false);
        }
    }
}

void SkillControl::SetSkill(SkillType s, float cooldown, float usingCooldown, COLORREF cColor, COLORREF useColor)
{
    SkillInfo info;   
    info.cooldown = cooldown;
    info.usingCooldown = usingCooldown;
    info.cColor = cColor;
    info.useColor = useColor;   

    m_skillMap[s] = info;
}

void SkillControl::ResetSkill(SkillType s)
{
    auto iter = m_skillMap.find(s);
    SkillInfo& info = iter->second;
    info.timer = info.cooldown;
    info.isUsing = false;
}

bool SkillControl::TryUse(SkillType s)
{
    auto iter = m_skillMap.find(s);
    if (iter == m_skillMap.end())
        return false;

    SkillInfo& info = iter->second;   
    if (info.isUsing || info.timer >0)
        return false;

    info.isUsing = true;
    info.usingTimer = info.usingCooldown;
    info.timer = info.cooldown + info.usingCooldown;
    return true;
}

bool SkillControl::CanUse(SkillType s)
{
    auto iter = m_skillMap.find(s);
    if (iter == m_skillMap.end())
        return false;

    SkillInfo& info = iter->second;
    if (info.isUsing || info.timer > 0)
        return false;
    return true;
}

bool SkillControl::IsEndSkill(SkillType s)
{
    auto iter = m_skillMap.find(s);
    if (iter == m_skillMap.end())
        return false;
    return !iter->second.isUsing;
}

void SkillControl::DrawRing(HDC hdc, Vector2 center, float radius, float ratio, COLORREF color, int width, bool reverse)
{
    ratio = std::clamp(ratio, 0.f, 1.f);
    float start = -PI / 2.f;              
    float sweep = 2.f * PI * ratio;    
    Utils::DrawArc(hdc, center, radius, start, sweep, color, width);
}
