#pragma once
#include "ISaveData.h"
#include "Action.h"
class KeyBindData : public ISaveData
{
public:
	KeyBindData(wstring buffer);
public:
	wstring Serialize() override;
	void SetBindMap(const std::map<Action, Key>& map) { m_bindKeyMap = map; }
	std::map<Action, Key> GetBindMap() const {return m_bindKeyMap; }
private:
	std::map<Action, Key> m_bindKeyMap;
};