#pragma once
#include "UIElement.h"

class SoundSlider;
class KeyBindElement;
class Panel;
class Text;
class Button;
class SettingUI :
    public UIElement
{
public:
    SettingUI();

public :
    void Update() override;
    void Render(HDC hdc) override;
    void Refresh() override;
    void RegisterClose(std::function<void()> callback) { m_closeEvent = std::move(callback); }
    void SetActive(bool active) override;
private:
    void SetKeyBindUI();
    void SetSoundUI();
    SoundSlider* CreateSlider(const wstring& label, int volume, std::function<void(int)> setVolume);
    void StartWaitKey(KeyBindElement* element);
    void EndWaitKey();
    void ResetKeyBind();
    void Close();

private:
    //사운드
    SoundSlider* m_sfxSld;
    SoundSlider* m_bgmSld;
    SoundSlider* m_masterSld;
    Panel* m_soundPanel;
    Text* m_soundTitle;

    //키 바인드
    Panel* m_keyPanel;
    Text* m_keyTitle;
    vector<KeyBindElement*> m_keyElements;
    Button* m_resetBtn;
    KeyBindElement* m_waitElement = nullptr;    // 키 입력을 기다리는 칸
    bool m_skipInput = false;                   // 칸을 누른 그 클릭이 바로 입력되지 않게

    bool m_endWait = false;                     // 다음 프레임에 대기를 끝냄

    Button* m_closeBtn;
    std::function<void()> m_closeEvent;
};

