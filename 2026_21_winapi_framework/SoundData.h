#pragma once
#include "ISaveData.h"
class SoundData :
    public ISaveData
{
public:
    SoundData(wstring buffer);
    void SetVolumes(int master, int sfx, int bgm) { m_masterVolum = master, m_sfxVolum = sfx, m_bgmVolum = bgm; }
    int GetMasterV() const { return m_masterVolum; }
    int GetSfxV() const { return m_sfxVolum; }
    int GetBgmV() const { return m_bgmVolum; }
    wstring Serialize() override;
private:
    int m_masterVolum = 50;
    int m_sfxVolum = 50;
    int m_bgmVolum = 50;
};

