#pragma once
#include "UIElement.h"
class Panel:public UIElement
{
public:
	Panel();
	void Render(HDC hdc) override;
};

