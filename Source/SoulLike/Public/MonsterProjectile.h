// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MonsterProjectile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

UCLASS()
class SOULLIKE_API AMonsterProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMonsterProjectile();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Projectile")
	void InitProjectile(AActor* Target);
	virtual void InitProjectile_Implementation(AActor* Target);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* CollisionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile")
	float Damage = 20.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile")
	float LifeSpan = 5.f;

	// 소환 후 발사까지 대기 시간 (0이면 즉시 발사)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile")
	float LaunchDelay = 0.f;

	// 유도 켜기/끄기 및 유도 유지 시간
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile|Homing")
	bool bEnableHoming = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile|Homing")
	float HomingDuration = 2.f;

	UPROPERTY(BlueprintReadOnly, Category = "Projectile")
	TWeakObjectPtr<AActor> TargetActor;

	FTimerHandle LaunchTimerHandle;
	FTimerHandle HomingTimerHandle;

	void Launch();
	void StopHoming();

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	
	UFUNCTION(BlueprintNativeEvent, Category = "Projectile")
	void OnProjectileHit(AActor* OtherActor, const FHitResult& Hit);
	virtual void OnProjectileHit_Implementation(AActor* OtherActor, const FHitResult& Hit);
public:	
	// Called every frame
	//virtual void Tick(float DeltaTime) override;

};
