#include "pch.h"
#include "DamageBlock.h"
#include "Rigidbody.h"
#include "BoxCollider.h"
#include "IDamageable.h"

DamageBlock::DamageBlock()
{
	AddComponent<BoxCollider>();
	Rigidbody* rb = AddComponent<Rigidbody>();
	rb->SetUseGravity(false);
	rb->SetIsKinematic(true);
	rb->SetMass(1000);
}

void DamageBlock::OnCollisionEnter(Collider* other)
{
	if (auto* damageable = dynamic_cast<IDamageable*>(other->GetOwner()))
	{
		//TODO 나중에 속력에따라 데미지를 더 주는 식으로 바꿀거임
		damageable->ApplyDamage(1);
	}
}
