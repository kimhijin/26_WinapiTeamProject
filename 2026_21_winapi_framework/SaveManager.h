#pragma once
#include "ISaveData.h"
#include "ISaveable.h"
class ISaveable;
enum class SaveType : BYTE
{
	KeyBind = 0,
	Volum = 1
};
class SaveManager
{
	DECLARE_SINGLE(SaveManager);
public:
	void Init();
	void RegisterSaveable(SaveType type, std::unique_ptr<ISaveable> saveable);
	void OnLoadDatas();
	void OnSaveDatas();
private:
	std::unique_ptr<ISaveData> TypeToData(SaveType type, wstring buffer);
private:
	std::map<SaveType, std::unique_ptr<ISaveData>> m_saveDataMap; 
	std::map<SaveType, std::unique_ptr<ISaveable>> m_saveMap;
};