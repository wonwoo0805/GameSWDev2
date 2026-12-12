// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotify_ThrowProjectile.h"
#include "MonsterBase.h"
#include "MonsterProjectile.h"
#include "Components/SkeletalMeshComponent.h"


void UAnimNotify_ThrowProjectile::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp || !ProjectileClass)
	{
		return;
	}

	if (AMonsterBase* Monster = Cast<AMonsterBase>(MeshComp->GetOwner()))
	{
		Monster->ThrowProjectile(ProjectileClass, SpawnSocketName);
	}
}