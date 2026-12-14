#include "pch.h"
#include "HealthModule.h"

void HealthModule::ApplyDamage(int damage)
{
	m_curHp = std::max(m_curHp - damage, 0);

	if (m_cgHpEvent)	// 비어 있는 function 을 부르면 예외가 나서 확인
		m_cgHpEvent(m_curHp, m_maxHp);

	if (m_curHp <= 0)
	{
		m_isDead = true;
		if (m_deadEvent)
			m_deadEvent();
	}
}
