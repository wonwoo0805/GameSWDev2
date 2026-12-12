// Fill out your copyright notice in the Description page of Project Settings.


#include "MonsterProjectile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// Sets default values
AMonsterProjectile::AMonsterProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComp"));
	CollisionComp->InitSphereRadius(25.f);
	CollisionComp->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	CollisionComp->OnComponentHit.AddDynamic(this, &AMonsterProjectile::OnHit);
	RootComponent = CollisionComp;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	MeshComp->SetupAttachment(CollisionComp);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = CollisionComp;
	ProjectileMovement->bAutoActivate = false; // InitProjectile 전까지 안 날아가게 대기
	ProjectileMovement->InitialSpeed = 800.f;
	ProjectileMovement->MaxSpeed = 800.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->ProjectileGravityScale = 0.f;
	ProjectileMovement->HomingAccelerationMagnitude = 2000.f;

}

void AMonsterProjectile::InitProjectile_Implementation(AActor* Target)
{
	TargetActor = Target;
	SetLifeSpan(LifeSpan);

	if (AActor* MyOwner = GetOwner())
	{
		CollisionComp->IgnoreActorWhenMoving(MyOwner, true);
	}

	if (LaunchDelay > 0.f)
	{
		GetWorldTimerManager().SetTimer(LaunchTimerHandle, this, &AMonsterProjectile::Launch, LaunchDelay, false);
	}
	else
	{
		Launch();
	}
}

void AMonsterProjectile::Launch()
{
	FVector Dir = GetActorForwardVector();
	if (TargetActor.IsValid())
	{
		Dir = (TargetActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		SetActorRotation(Dir.Rotation());
	}

	ProjectileMovement->Activate();
	ProjectileMovement->Velocity = Dir * ProjectileMovement->InitialSpeed;

	if (bEnableHoming && TargetActor.IsValid())
	{
		ProjectileMovement->bIsHomingProjectile = true;
		ProjectileMovement->HomingTargetComponent = TargetActor->GetRootComponent();

		if (HomingDuration > 0.f)
		{
			GetWorldTimerManager().SetTimer(HomingTimerHandle, this, &AMonsterProjectile::StopHoming, HomingDuration, false);
		}
	}
}

void AMonsterProjectile::StopHoming()
{
	ProjectileMovement->bIsHomingProjectile = false;
}

void AMonsterProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!OtherActor || OtherActor == this || OtherActor == GetOwner())
	{
		return;
	}

	OnProjectileHit(OtherActor, Hit);
}

void AMonsterProjectile::OnProjectileHit_Implementation(AActor* OtherActor, const FHitResult& Hit)
{
	UGameplayStatics::ApplyDamage(OtherActor, Damage, GetInstigatorController(), this, UDamageType::StaticClass());
	Destroy();
}



