#pragma once
class ISkil
{
public:
	~ISkil() = default;
public:
	virtual void Render(HDC hdc) = 0;
	virtual
};