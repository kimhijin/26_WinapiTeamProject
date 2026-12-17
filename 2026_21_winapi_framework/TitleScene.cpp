#include "pch.h"
#include "TitleScene.h"
#include "UIElement.h"
#include "Text.h"

void TitleScene::Init()
{
	Text* text = AddObject<Text>(Layer::UI);
	text->SetAnchor({ Anchor::LeftTop, Anchor::Center });
	text->SetRect({ 0, 10, 100, 100 });
	text->SetText(L"æ»≥Á«œººø‰");
}
