#include "pch.h"
#include "HealthModule.h"

void HealthModule::ApplyDamage(int damage)
{
	m_curHp = std::max(m_curHp - damage, 0);

	m_cgHpEvent(m_curHp, m_maxHp);

	if (m_curHp <= 0)
	{
		m_isDead = true;
		m_deadEvent();
	}
}
