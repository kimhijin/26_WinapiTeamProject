#pragma once
#include "Component.h"
class HealthModule : public Component
{
public:
	void SetMaxHp(int max) { m_maxHp = max; m_curHp = max; }
	void SetHpChangedEvent(std::function<void(int, int)> e) { m_cgHpEvent = std::move(e); }
	void SetDeadEvent(std::function<void()> e) { m_deadEvent = std::move(e); }
	const int GetMaxHp() const { return m_maxHp; }
	const int GetCurHp() const { return m_curHp; }
	const bool IsDead() const { return m_isDead; }
	void ApplyDamage(int damage);
private:
	int m_maxHp = 0;
	int m_curHp = 0;
	bool m_isDead = false;
	//첫번째가 Hp, 두번째가 MaxHp
	std::function<void(int, int)> m_cgHpEvent; 
	std::function<void()> m_deadEvent;
};

