#include "pch.h"
#include "Panel.h"

Panel::Panel()
{

}

void Panel::Render(HDC hdc)
{
	Utils::DrawRect(hdc, GetPos(), GetSize());
}
