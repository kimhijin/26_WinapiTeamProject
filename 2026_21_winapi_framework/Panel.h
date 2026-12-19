#pragma once
#include "UIElement.h"
class Texture;
class Panel:public UIElement
{
public:
	Panel();
	void Render(HDC hdc) override;
public:
	void SetTexture(wstring key);
private:
	Texture* m_tex = nullptr;
};

