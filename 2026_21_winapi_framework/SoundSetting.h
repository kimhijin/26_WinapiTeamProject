#pragma once
#include"ISaveable.h"
#include "SoundData.h"

class SoundSetting : public ISaveable
{
public:
    void OnLoadData(const ISaveData* data) override;
    void OnSaveData(ISaveData* data) override;
public:
    void DefaultSetting();
    static int GetMasterV() { return m_masterVolum; }
    static int GetSfxV() { return m_sfxVolum; }
    static int GetBgmV() { return m_bgmVolum; }
    static void SetMasterV(int volume) { m_masterVolum = volume; }
    static void SetSfxV(int volume) { m_sfxVolum = volume; }
    static void SetBgmV(int volume) { m_bgmVolum = volume; }
    static void Apply();
private:
    inline static int m_bgmVolum = 100;
    inline static int m_sfxVolum = 100;
    inline static int m_masterVolum = 100;
};

