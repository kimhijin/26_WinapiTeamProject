#include "pch.h"
#include "GameScene.h"
#include "Tower.h"
#include "EnemySpawner.h"
#include "CollisionManager.h"
#include "Player.h"
#include "Bounds.h"
#include "CameraShake.h"
#include "WindowBump.h"
#include "GameOver.h"
#include "SoundManager.h"

void GameScene::Init()
{
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Obstacle, Layer::Enemy, true);		// 鸥况 - 利
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Obstacle, Layer::EnemyBullet, true);	// 鸥况 - 历拜 藕券
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Effect, Layer::Obstacle, true);		// 气惯 - 鸥况
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Effect, Layer::Enemy, true);		// 气惯 - 利
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Player, Layer::Enemy, true);		// 气惯 - 利
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Player, Layer::Default, true);		// 气惯 - 利
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::DamageBlock, Layer::Default, true);		// 气惯 - 利
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::DamageBlock, Layer::Enemy, true);		// 气惯 - 利
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::DamageBlock, Layer::Player, true);		// 气惯 - 利
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Player, Layer::Effect, true);		// 敲饭捞绢 - 酒捞袍

	Object* player = AddObject<Player>(Layer::Player);
	player->SetSize({ 50,50 });
	player->SetPos({ 200, 200 });

	Tower* tower = AddObject<Tower>(Layer::Obstacle);
	tower->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	tower->SetMaxHp(500);

	EnemySpawner* spawner = AddObject<EnemySpawner>(Layer::Default);
	spawner->SetTarget(tower);
	spawner->SetSpawnRange(200.f, 300.f);


	Object* reverseBox = AddObject<Bounds>(Layer::DamageBlock);

	AddObject<CameraShake>(Layer::BackGround);
	AddObject<WindowBump>(Layer::Default);

	GameOver* gameOver = AddObject<GameOver>(Layer::UI);
	gameOver->SetTower(tower);

	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\InGame.mp3");
	GET_SINGLE(SoundManager)->Load("EnemyHit", L"Sound\\EnemyHit.wav");
	GET_SINGLE(SoundManager)->Load("EnemyDie", L"Sound\\EnemyDie.wav");
	GET_SINGLE(SoundManager)->Load("BomberExplode", L"Sound\\BomberExplode.wav");
	GET_SINGLE(SoundManager)->Load("TowerHit", L"Sound\\TowerHit.wav");
}
