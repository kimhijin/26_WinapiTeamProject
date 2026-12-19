#include "pch.h"
#include "KeyBindElement.h"
#include "SceneManager.h"
#include "SettingButton.h"
#include "Text.h"

KeyBindElement::KeyBindElement()
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	m_btn = scene->AddObject<SettingButton>(Layer::Setting);
	m_btn->SetZOrder(SettingZ::Element);
	m_btn->SetAnchor({ Anchor::Center, Anchor::RightBottom });
	m_btn->SetPivot({ 0.5f, 1.f });
	m_title = scene->AddObject<Text>(Layer::Setting);
	m_title->SetZOrder(SettingZ::Text);
	m_title->SetAnchor({ Anchor::Stretch, Anchor::RightBottom });
	m_title->SetPivot({ 0.5f, 1.f });
}

void KeyBindElement::Init(Action action, Key key)
{
	m_action = action;
	m_title->SetText(GetActionStr(action));
	SetKey(key);
}

void KeyBindElement::SetKey(Key key)
{
	m_key = key;
	SetSelect(false);
}

void KeyBindElement::SetSelect(bool select)
{
	m_selecte = select;
	m_btn->SetText(m_selecte ? L"입력..." : GetKeyStr(m_key));
}

void KeyBindElement::RegisterClick(std::function<void()> callback)
{
	m_btn->RegisterClickDown(std::move(callback));
}

void KeyBindElement::Refresh()
{
	UIElement::Refresh();

	RECT parent = Utils::MakeRect(GetPos(), GetSize());
	m_btn->SetParentScale(parent);
	m_title->SetParentScale(parent);

	// 아래는 버튼, 그 위는 이름 (이름은 길어서 양옆으로 조금 튀어나가게)
	m_btn->SetRect({ 0, 0, (LONG)GetSize().x, 32 });
	m_title->SetRect({ -18, 35, -18, 16 });
}

void KeyBindElement::SetActive(bool active)
{
	UIElement::SetActive(active);
	m_btn->SetActive(active);
	m_title->SetActive(active);
}

wstring KeyBindElement::GetActionStr(Action action)
{
	switch (action)
	{
	case Action::Jump:
		return L"점프/줄감기";
	case Action::Heavy:
		return L"중량화";
	case Action::Dash:
		return L"대쉬";
	case Action::Rope:
		return L"로프발사";
	case Action::Left:
		return L"좌";
	case Action::Up:
		return L"상";
	case Action::Down:
		return L"하";
	case Action::Right:
		return L"우";
	default:
		return L"값을 잘못 넣음";
	}
}

wstring KeyBindElement::GetKeyStr(Key key)
{
	switch (key)
	{
	case Key::LBUTTON: return L"LMB";
	case Key::RBUTTON: return L"RMB";
	case Key::MBUTTON: return L"MMB";
	case Key::LEFT:    return L"LEFT";
	case Key::RIGHT:   return L"RIGHT";
	case Key::UP:      return L"UP";
	case Key::DOWN:    return L"DOWN";
	case Key::SPACE:   return L"SPACE";
	case Key::ENTER:   return L"ENTER";
	case Key::ESC:     return L"ESC";
	case Key::TAB:     return L"TAB";
	case Key::LSHIFT:  return L"LSHIFT";
	case Key::LCTRL:   return L"LCTRL";
	case Key::LALT:    return L"LALT";
	case Key::A: return L"A";
	case Key::B: return L"B";
	case Key::C: return L"C";
	case Key::D: return L"D";
	case Key::E: return L"E";
	case Key::F: return L"F";
	case Key::G: return L"G";
	case Key::H: return L"H";
	case Key::I: return L"I";
	case Key::J: return L"J";
	case Key::K: return L"K";
	case Key::L: return L"L";
	case Key::M: return L"M";
	case Key::N: return L"N";
	case Key::O: return L"O";
	case Key::P: return L"P";
	case Key::Q: return L"Q";
	case Key::R: return L"R";
	case Key::S: return L"S";
	case Key::T: return L"T";
	case Key::U: return L"U";
	case Key::V: return L"V";
	case Key::W: return L"W";
	case Key::X: return L"X";
	case Key::Y: return L"Y";
	case Key::Z: return L"Z";
	case Key::NUM0: return L"0";
	case Key::NUM1: return L"1";
	case Key::NUM2: return L"2";
	case Key::NUM3: return L"3";
	case Key::NUM4: return L"4";
	case Key::NUM5: return L"5";
	case Key::NUM6: return L"6";
	case Key::NUM7: return L"7";
	case Key::NUM8: return L"8";
	case Key::NUM9: return L"9";
	case Key::F1:  return L"F1";
	case Key::F2:  return L"F2";
	case Key::F3:  return L"F3";
	case Key::F4:  return L"F4";
	case Key::F5:  return L"F5";
	case Key::F6:  return L"F6";
	case Key::F7:  return L"F7";
	case Key::F8:  return L"F8";
	case Key::F9:  return L"F9";
	case Key::F10: return L"F10";
	case Key::F11: return L"F11";
	case Key::F12: return L"F12";

	default: return L"값을 잘못 넣음";
	}
}
