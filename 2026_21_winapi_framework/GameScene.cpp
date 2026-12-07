#include "pch.h"
#include "GameScene.h"
#include "Tower.h"
#include "EnemySpawner.h"
#include "CollisionManager.h"

void GameScene::Init()
{
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Default, Layer::Enemy, true);

	Tower* tower = AddObject<Tower>(Layer::Default);
	tower->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	tower->SetMaxHp(100);

	EnemySpawner* spawner = AddObject<EnemySpawner>(Layer::Default);
	spawner->SetTarget(tower);
	spawner->SetInterval(1.5f);
	spawner->SetSpawnRange(200.f, 300.f);
}
