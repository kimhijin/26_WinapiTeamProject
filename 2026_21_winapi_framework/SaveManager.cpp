#include "pch.h"
#include "SaveManager.h"
#include "KeyBind.h"
#include "SoundSetting.h"

void SaveManager::Init()
{
	RegisterSaveable(SaveType::KeyBind, std::make_unique<KeyBind>());
	RegisterSaveable(SaveType::Volum, std::make_unique<SoundSetting>());
	OnLoadDatas();
}

void SaveManager::RegisterSaveable(SaveType type, std::unique_ptr<ISaveable> saveable)
{
	m_saveMap[type] = move(saveable);
}

void SaveManager::OnLoadDatas()
{
	for (auto& [type, saveable] : m_saveMap)
	{
		fs::path outputPath = Utils::GetOutputPath();
		wstring path = std::format(L"{0}\\build\\SaveData\\{1}.txt", outputPath.wstring(), (int)type);
		std::wifstream saveFile(path);

		std::wstringstream sStream;
		sStream << saveFile.rdbuf();
		wstring buffer = sStream.str();
		
		m_saveDataMap[type] = move(TypeToData(type, buffer));
		saveable->OnLoadData(m_saveDataMap[type].get()); 

		saveFile.close();
	}

}

void SaveManager::OnSaveDatas()
{
	for (auto& [type, saveable] : m_saveMap)
	{
		auto iter = m_saveDataMap.find(type);
		if (iter == m_saveDataMap.end())
		{
			m_saveDataMap[type] = move(TypeToData(type, L""));
			iter = m_saveDataMap.find(type);
		}

		fs::path outputPath = Utils::GetOutputPath();
		wstring path = std::format(L"{0}\\build\\SaveData\\{1}.txt", outputPath.wstring(), (int)type);
		std::wofstream saveFile(path); //기본값이 out 하고 trunc이기 때문에 추가할 필요없음

		ISaveData* saveData = iter->second.get();
		saveable->OnSaveData(saveData);
		wstring saveStr = saveData->Serialize();

		saveFile << saveStr;

		saveFile.close();
	}
}

std::unique_ptr<ISaveData> SaveManager::TypeToData(SaveType type, wstring buffer)
{
	switch (type)
	{
	case SaveType::KeyBind:
		return std::make_unique<KeyBindData>(buffer);
	case SaveType::Volum:
		return std::make_unique<SoundData>(buffer);
	}

	return nullptr;
}
