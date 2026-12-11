#include "pch.h"
#include "HjScene.h"
#include"Player.h"
#include"Obstacle.h"
#include"HitObject.h"
#include "Bounds.h"

#include"CollisionManager.h"

void HjScene::Init()
{
	Object* player = AddObject<Player>(Layer::Player);
	Object* obstacle = AddObject<Obstacle>(Layer::Obstacle);
	Object* obstacle2 = AddObject<HitObject>(Layer::Obstacle);
	Object* hitObj = AddObject<HitObject>(Layer::Obstacle);

	Object* reverseBox = AddObject<Bounds>(Layer::DamageBlock);
	obstacle->SetPos({ 300,100 });
	obstacle->SetSize({ 50,50 });
	obstacle2->SetPos({ 100,150 });
	obstacle2->SetSize({ 50,50 });
	hitObj->SetPos({ 500,150 });
	hitObj->SetSize({ 50,50 });
	player->SetSize({ 50,50 });
	player->SetPos({ 200, 200 });

	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Player, Layer::Player, true);
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Player, Layer::Obstacle, true);
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Player, Layer::DamageBlock, true);
	GET_SINGLE(CollisionManager)->SetLayerCollision(Layer::Obstacle, Layer::DamageBlock, true);
}
