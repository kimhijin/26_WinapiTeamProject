#include "pch.h"
#include "Bounds.h"
#include "Core.h"
#include "SceneManager.h"
#include "DamageBlock.h"
#include "WindowBump.h"

Bounds::Bounds()
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	Vector2 center = GET_SINGLE(Core)->GetCenterPoint();

	float width = WINDOW_WIDTH;
	float height = WINDOW_HEIGHT ;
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
		// 위/아래 벽이 바깥으로 옮겨져도 모서리에 틈이 안 생기게 위아래로 wallSize 씩 더 길게
		{ wallSize, height + (wallSize * 2) },
		{ wallSize, height + (wallSize * 2) }
	};

	for (int i = 0; i < 4; i++)
	{
		DamageBlock* block = scene->AddObject<DamageBlock>(Layer::DamageBlock);
		block->SetPos(positions[i]);
		block->SetSize(sizes[i]);
		m_walls[i] = block;
		m_wallBasePos[i] = positions[i];
	}

	SetSize({ WINDOW_WIDTH *SCALE , WINDOW_HEIGHT * SCALE });
	SetPos(center);
}

void Bounds::Update()
{
	// 창이 늘어난 만큼 벽도 바깥으로 (창은 화면 픽셀이라 SCALE 로 나눠서 게임 좌표로)
	const RECT& bump = WindowBump::GetBump();
	Vector2 offsets[4] = {
		{ 0.f, -(float)bump.top / SCALE },
		{ 0.f, (float)bump.bottom / SCALE },
		{ -(float)bump.left / SCALE, 0.f },
		{ (float)bump.right / SCALE, 0.f }
	};
	for (int i = 0; i < 4; i++)
		m_walls[i]->SetPos(m_wallBasePos[i] + offsets[i]);
}

void Bounds::Render(HDC hdc)
{
}
