#include "pch.h"
#include "SoundSetting.h"
#include "SoundData.h"
#include "SoundManager.h"

void SoundSetting::OnLoadData(const ISaveData* data)
{
	DefaultSetting();

	if (data != nullptr)
	{
		const SoundData* soundData = static_cast<const SoundData*>(data);
		m_masterVolum = soundData->GetMasterV();
		m_sfxVolum = soundData->GetSfxV();
		m_bgmVolum = soundData->GetBgmV();
	}

	Apply();
}

void SoundSetting::OnSaveData(ISaveData* data)
{
	if (data == nullptr)
		return;

	static_cast<SoundData*>(data)->SetVolumes(m_masterVolum, m_sfxVolum, m_bgmVolum);
}

void SoundSetting::DefaultSetting()
{
	m_bgmVolum = 50;
	m_sfxVolum = 50;
	m_masterVolum = 50;
}

void SoundSetting::Apply()
{
	// SoundManager에 마스터 볼륨이 없어서 각각에 곱해서 적용
	float master = m_masterVolum / 100.f;
	GET_SINGLE(SoundManager)->SetBGMVolume(m_bgmVolum / 100.f * master);
	GET_SINGLE(SoundManager)->SetSFXVolume(m_sfxVolum / 100.f * master);
}
