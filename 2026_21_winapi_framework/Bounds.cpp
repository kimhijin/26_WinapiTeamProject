#include "pch.h"
#include "Bounds.h"
#include "Core.h"
#include "SceneManager.h"
#include "DamageBlock.h"

Bounds::Bounds()
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	Vector2 center = GET_SINGLE(Core)->GetCenterPoint();

	float width = WINDOW_WIDTH * SCALE;
	float height = WINDOW_HEIGHT * SCALE;
	float wallSize = 50.f;

	Vector2 positions[4] = {
		{ center.x, center.y - (height / 2) - (wallSize / 2) },
		{ center.x, center.y + (height / 2) + (wallSize / 2) },
		{ center.x - (width / 2) - (wallSize / 2), center.y },
		{ center.x + (width / 2) + (wallSize / 2), center.y }
	};

	Vector2 sizes[4] = {
		{ width + (wallSize * 2), wallSize },
		{ width + (wallSize * 2), wallSize },
		{ wallSize, height },
		{ wallSize, height } 
	};

	for (int i = 0; i < 4; i++)
	{
		DamageBlock* block = scene->AddObject<DamageBlock>(Layer::DamageBlock);
		block->SetPos(positions[i]);
		block->SetSize(sizes[i]);
	}

	SetSize({ WINDOW_WIDTH *SCALE , WINDOW_HEIGHT * SCALE });
	SetPos(center);
}

void Bounds::Update()
{

}

void Bounds::Render(HDC hdc)
{
}
