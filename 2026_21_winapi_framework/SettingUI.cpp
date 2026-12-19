#include "pch.h"
#include "SettingUI.h"
#include "SceneManager.h"
#include "SaveManager.h"
#include "KeyBind.h"
#include "SoundSlider.h"
#include "KeyBindElement.h"
#include "Panel.h"
#include "SettingButton.h"
#include "Text.h"
#include "SoundSetting.h"

// 바꿀 수 있는 키 목록 (ESC는 입력 취소용이라 제외)
static const vector<Key>& GetBindableKeys()
{
	static const vector<Key> keys = []()
		{
			vector<Key> result =
			{
				Key::LBUTTON, Key::RBUTTON, Key::MBUTTON,
				Key::LEFT, Key::RIGHT, Key::UP, Key::DOWN,
				Key::SPACE, Key::ENTER, Key::TAB,
				Key::LSHIFT, Key::LCTRL, Key::LALT,
			};
			for (int key = (int)Key::A; key <= (int)Key::Z; ++key)
				result.push_back((Key)key);
			for (int key = (int)Key::NUM0; key <= (int)Key::NUM9; ++key)
				result.push_back((Key)key);
			for (int key = (int)Key::F1; key <= (int)Key::F12; ++key)
				result.push_back((Key)key);
			return result;
		}();
	return keys;
}

SettingUI::SettingUI()
{
	SetKeyBindUI();
	SetSoundUI();

	m_closeBtn = GET_SINGLE(SceneManager)->GetCurScene()->AddObject<SettingButton>(Layer::Setting);
	m_closeBtn->SetZOrder(SettingZ::Element);
	m_closeBtn->SetAnchor({ Anchor::RightBottom, Anchor::LeftTop });
	m_closeBtn->SetPivot({ 0.f, 1.f });
	m_closeBtn->SetText(L"X");
	m_closeBtn->RegisterClickDown([this]() {Close(); });

	Refresh();
}

void SettingUI::Update()
{
	if (m_waitElement == nullptr)
		return;

	if (m_endWait)
	{
		m_endWait = false;
		EndWaitKey();
		return;
	}

	if (m_skipInput)
	{
		m_skipInput = false;
		return;
	}

	if (GET_KEYDOWN(Key::ESC))
	{
		EndWaitKey();
		return;
	}

	for (Key key : GetBindableKeys())
	{
		if (!GET_KEYDOWN(key))
			continue;
		KeyBind::SetBindKey(m_waitElement->GetAction(), key);
		m_waitElement->SetKey(key);
		// SettingUI가 버튼보다 먼저 Update돼서, 바로 끝내면 같은 클릭에 버튼이 또 눌림
		m_endWait = true;
		return;
	}
}

void SettingUI::Render(HDC hdc)
{
	Utils::DrawRect(hdc, GetPos(), GetSize());
}

void SettingUI::Refresh()
{
	UIElement::Refresh();

	RECT parent = Utils::MakeRect(GetPos(), GetSize());

	// 왼쪽: 키바인드
	m_keyPanel->SetParentScale(parent);
	m_keyPanel->SetRect({ 12, 23, 282, 13 });
	RECT keyRect = Utils::MakeRect(m_keyPanel->GetPos(), m_keyPanel->GetSize());

	m_keyTitle->SetParentScale(keyRect);
	m_keyTitle->SetRect({ 0, 10, 0, 24 });

	constexpr int COLUMN = 4;
	constexpr int GAP_X = 66;
	constexpr int GAP_Y = 62;
	for (int i = 0; i < (int)m_keyElements.size(); ++i)
	{
		// Center 앵커는 left가 클수록 왼쪽
		LONG left = (LONG)((1.5f - i % COLUMN) * GAP_X);
		LONG top = 45 + i / COLUMN * GAP_Y;
		m_keyElements[i]->SetParentScale(keyRect);
		m_keyElements[i]->SetRect({ left, top, 54, 52 });
	}

	m_resetBtn->SetParentScale(keyRect);
	m_resetBtn->SetRect({ 0, 20, 120, 32 });

	// 오른쪽: 사운드
	m_soundPanel->SetParentScale(parent);
	m_soundPanel->SetRect({ 12, 23, 282, 13 });
	RECT soundRect = Utils::MakeRect(m_soundPanel->GetPos(), m_soundPanel->GetSize());

	m_soundTitle->SetParentScale(soundRect);
	m_soundTitle->SetRect({ 0, 10, 0, 24 });

	LONG sliderLeft = 80;
	for (SoundSlider* slider : { m_bgmSld, m_sfxSld, m_masterSld })
	{
		slider->SetParentScale(soundRect);
		slider->SetRect({ sliderLeft, 45, 70, 20 });
		sliderLeft -= 80;
	}

	m_closeBtn->SetParentScale(parent);
	m_closeBtn->SetRect({ 12, 3, 22, 18 });
}

void SettingUI::SetActive(bool active)
{
	// 키 입력을 기다리던 중에 꺼지면 대기를 취소
	if (!active && m_waitElement != nullptr)
	{
		EndWaitKey();
		m_endWait = false;
		m_skipInput = false;
	}

	UIElement::SetActive(active);

	m_keyPanel->SetActive(active);
	m_keyTitle->SetActive(active);
	for (KeyBindElement* element : m_keyElements)
		element->SetActive(active);
	m_resetBtn->SetActive(active);

	m_soundPanel->SetActive(active);
	m_soundTitle->SetActive(active);
	for (SoundSlider* slider : { m_bgmSld, m_sfxSld, m_masterSld })
		slider->SetActive(active);

	m_closeBtn->SetActive(active);
}



void SettingUI::SetKeyBindUI()
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();

	m_keyPanel = scene->AddObject<Panel>(Layer::Setting);
	m_keyPanel->SetZOrder(SettingZ::Panel);
	m_keyPanel->SetAnchor({ Anchor::LeftTop, Anchor::Stretch });
	m_keyPanel->SetPivot({ 0.f, 0.5f });

	m_keyTitle = scene->AddObject<Text>(Layer::Setting);
	m_keyTitle->SetZOrder(SettingZ::Title);
	m_keyTitle->SetAnchor({ Anchor::Stretch, Anchor::LeftTop });
	m_keyTitle->SetPivot({ 0.5f, 1.f });
	m_keyTitle->SetText(L"키바인드");

	// 화면에 보이는 순서 (4개씩 2줄, 점프/줄감기는 글자가 길어서 안쪽 칸에)
	for (int i =0; i<(int)Action::END; i++)
	{
		Action action = (Action)i;

		KeyBindElement* element = scene->AddObject<KeyBindElement>(Layer::Setting);
		element->SetZOrder(SettingZ::Element);
		element->SetAnchor({ Anchor::Center, Anchor::LeftTop });
		element->SetPivot({ 0.5f, 1.f });
		element->Init(action, KeyBind::GetBindKey(action));
		element->RegisterClick([this, element]() {StartWaitKey(element); });
		m_keyElements.push_back(element);
	}

	m_resetBtn = scene->AddObject<SettingButton>(Layer::Setting);
	m_resetBtn->SetZOrder(SettingZ::Element);
	m_resetBtn->SetAnchor({ Anchor::Center, Anchor::RightBottom });
	m_resetBtn->SetPivot({ 0.5f, 1.f });
	m_resetBtn->SetText(L"초기화");
	m_resetBtn->RegisterClickDown([this]() {ResetKeyBind(); });
}

void SettingUI::SetSoundUI()
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();

	m_soundPanel = scene->AddObject<Panel>(Layer::Setting);
	m_soundPanel->SetZOrder(SettingZ::Panel);
	m_soundPanel->SetAnchor({ Anchor::RightBottom, Anchor::Stretch });
	m_soundPanel->SetPivot({ 0.f, 0.5f });

	m_soundTitle = scene->AddObject<Text>(Layer::Setting);
	m_soundTitle->SetZOrder(SettingZ::Title);
	m_soundTitle->SetAnchor({ Anchor::Stretch, Anchor::LeftTop });
	m_soundTitle->SetPivot({ 0.5f, 1.f });
	m_soundTitle->SetText(L"사운드 설정");

	m_bgmSld = CreateSlider(L"BGM", SoundSetting::GetBgmV(), SoundSetting::SetBgmV);
	m_sfxSld = CreateSlider(L"SFX", SoundSetting::GetSfxV(), SoundSetting::SetSfxV);
	m_masterSld = CreateSlider(L"MASTER", SoundSetting::GetMasterV(), SoundSetting::SetMasterV);
}

SoundSlider* SettingUI::CreateSlider(const wstring& label, int volume, std::function<void(int)> setVolume)
{
	SoundSlider* slider = GET_SINGLE(SceneManager)->GetCurScene()->AddObject<SoundSlider>(Layer::Setting);
	slider->SetZOrder(SettingZ::Element);
	slider->SetAnchor({ Anchor::Center, Anchor::Stretch });
	slider->SetLabel(label);
	slider->SetValue(volume);
	slider->RegisterChange([setVolume](int value)
		{
			setVolume(value);
			SoundSetting::Apply();
		});
	return slider;
}

void SettingUI::StartWaitKey(KeyBindElement* element)
{
	// 대기 중의 클릭은 LMB 입력으로 처리됨
	if (m_waitElement != nullptr)
		return;

	m_waitElement = element;
	m_waitElement->SetSelect(true);
	m_skipInput = true;
	for (SoundSlider* slider : { m_bgmSld, m_sfxSld, m_masterSld })
		slider->SetLock(true);
}

void SettingUI::EndWaitKey()
{
	m_waitElement->SetSelect(false);
	m_waitElement = nullptr;
	for (SoundSlider* slider : { m_bgmSld, m_sfxSld, m_masterSld })
		slider->SetLock(false);
}

void SettingUI::ResetKeyBind()
{
	if (m_waitElement != nullptr)
		return;

	KeyBind::DefaultSetting();
	for (KeyBindElement* element : m_keyElements)
		element->SetKey(KeyBind::GetBindKey(element->GetAction()));
}

void SettingUI::Close()
{
	if (m_waitElement != nullptr)
		return;


	GET_SINGLE(SaveManager)->OnSaveDatas();
	if (m_closeEvent)
		m_closeEvent();

	SetActive(false);
}
