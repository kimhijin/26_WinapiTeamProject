#include "pch.h"
#include "SoundData.h"


SoundData::SoundData(wstring buffer)
{
    if (buffer == L"")
        return;
    std::wistringstream in(buffer);
    in >> m_masterVolum >> m_sfxVolum >> m_bgmVolum;
}

wstring SoundData::Serialize()
{
	return std::format(L"{0} {1} {2}", m_masterVolum, m_sfxVolum, m_bgmVolum);

}
