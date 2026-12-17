#pragma once
enum class Action : BYTE
{
	Jump ,
	Heavy,
	Dash,
	Rope,
	RopePull,
	Left,
	Up,
	Down,
	Right,
	END
};
enum class SkillType : BYTE
{
	Heavy =1,
	Dash = 2,
	Rope = 3,
};
enum class Layer
{
	BackGround,
	Default,
	Enemy,
	Player,
	DamageBlock,
	EnemyBullet,
	Effect,
	Caster,
	Obstacle,
	UI,
	END
};

enum class BrushType
{
	Hollow,
	Pink,
	END
};
enum class PenType
{
	Green,
	Red,
	END
};
enum class FontType
{

};