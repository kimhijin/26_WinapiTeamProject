#include "pch.h"
#include "GameScene.h"
#include "Tower.h"
#include "EnemySpawner.h"
#include "CollisionManager.h"

void GameScene::Init()
{
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Default, Layer::Enemy, true);		// 鸥况 - 利
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Default, Layer::EnemyBullet, true);	// 鸥况 - 历拜 藕券
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Effect, Layer::Default, true);		// 气惯 - 鸥况
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Effect, Layer::Enemy, true);		// 气惯 - 利

	Tower* tower = AddObject<Tower>(Layer::Default);
	tower->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	tower->SetMaxHp(100);

	EnemySpawner* spawner = AddObject<EnemySpawner>(Layer::Default);
	spawner->SetTarget(tower);
	spawner->SetInterval(1.5f);
	spawner->SetSpawnRange(200.f, 300.f);
}
