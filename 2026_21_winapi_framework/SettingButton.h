#pragma once
#include "Button.h"

// Layer::Setting 안에서 그리는 순서 (클수록 앞)
namespace SettingZ
{
	constexpr int Panel = 1;
	constexpr int Title = 2;
	constexpr int Element = 3;	// 버튼, 슬라이더, 키바인드 칸
	constexpr int Text = 4;		// 버튼 위의 글자
	constexpr int Line = 4;
	constexpr int Handle = 5;
}

// 글자까지 Setting 레이어에 그리는 버튼
class SettingButton : public Button
{
public:
	SettingButton() : Button(Layer::Setting, SettingZ::Text) {}
};
