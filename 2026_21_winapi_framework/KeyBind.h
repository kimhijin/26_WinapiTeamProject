#pragma once
#include "ISaveable.h"
#include"SaveManager.h"
#include "KeyBindData.h"
class KeyBind : public ISaveable
{
public:
	void OnLoadData(const ISaveData* data) override;
	void OnSaveData(ISaveData* data) override;
public:
	static void DefaultSetting();
	static void SetBindKey(Action action, Key key) { m_bindKeyMap[action] = key; }
	const static Key GetBindKey(Action action) { return m_bindKeyMap.find(action)->second; }
public:
	inline static std::map<Action, Key> m_bindKeyMap = {};
};