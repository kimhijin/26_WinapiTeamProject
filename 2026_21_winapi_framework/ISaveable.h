#pragma once

class ISaveData;
class ISaveable
{
public:
	virtual ~ISaveable() = default;
	virtual void OnLoadData(const ISaveData* data) = 0;
	virtual void OnSaveData(ISaveData* data) = 0;
};