#include "pch.h"
#include "KeyBind.h"
#include "KeyBindData.h"
inline static std::map<Action, Key> m_bindKeyMap;
void KeyBind::OnLoadData(const ISaveData* data)
{
	DefaultSetting();                 // 항상 먼저

	if (data == nullptr)
		return;

	const KeyBindData* keyData = static_cast<const KeyBindData*>(data);
	for (const auto& [action, key] : keyData->GetBindMap())
		m_bindKeyMap[action] = key;
}

void KeyBind::OnSaveData(ISaveData* data)
{
	if (data == nullptr) return;
	static_cast<KeyBindData*>(data)->SetBindMap(m_bindKeyMap);
}

void KeyBind::DefaultSetting()
{
	m_bindKeyMap.clear();
	m_bindKeyMap[Action::Up] = Key::W;
	m_bindKeyMap[Action::Left] = Key::A;
	m_bindKeyMap[Action::Down] = Key::S;
	m_bindKeyMap[Action::Right] = Key::D;
	m_bindKeyMap[Action::Dash] = Key::RBUTTON;
	m_bindKeyMap[Action::Heavy] = Key::LSHIFT;
	m_bindKeyMap[Action::Jump] = Key::SPACE;
	m_bindKeyMap[Action::Rope] = Key::LBUTTON;
	m_bindKeyMap[Action::RopePull] = Key::SPACE;
}
