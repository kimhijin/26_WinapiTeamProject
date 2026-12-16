#pragma once
#include "pch.h"
class ISaveData
{
public:
	virtual ~ISaveData() = default;
	virtual wstring Serialize() = 0;
};