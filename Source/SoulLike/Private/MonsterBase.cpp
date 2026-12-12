// Fill out your copyright notice in the Description page of Project Settings.


#include "MonsterBase.h"
#include "Engine/DamageEvents.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "BossHUDWidget.h"
#include "Blueprint/UserWidget.h"
#include "LootItem.h"
#include "LootInventory.h"
#include "MonsterProjectile.h"

// Sets default values
AMonsterBase::AMonsterBase()
{
	MaxHealth = 200.f;
	CurrentHealth = MaxHealth;
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	// 레벨에 배치되거나 스폰될 때 자동으로 AIController가 빙의되도록 설정
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
	}

}

// Called when the game starts or when spawned
void AMonsterBase::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
	for (TPair<FName, FDestructiblePart>& Pair : DestructibleParts)
	{
		Pair.Value.CurrentHealth = Pair.Value.MaxHealth;
		Pair.Value.bIsDestroyed = false;
	}
	
}

// Called every frame
void AMonsterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsDead || CurrentHealth <= 0.f || bIsAttacking)
	{
		return;
	}

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		return;
	}

	FVector ToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
	ToPlayer.Z = 0.f;
	const float DistToPlayer = ToPlayer.Size();

	//Show HUD If Monster is chasing Character
	if (DistToPlayer <= ChaseRange && !bIsHUD) {
		ShowBossHUD();
	}
	else if (DistToPlayer > ChaseRange && bIsHUD) {
		HideBossHUD();
	}

	if (DistToPlayer > DetectRange)
	{
		return;
	}

	// 시선 회전
	const FVector DirToPlayer = ToPlayer.GetSafeNormal();
	FRotator TargetRot = DirToPlayer.Rotation();
	TargetRot.Pitch = 0.f;
	TargetRot.Roll = 0.f;
	if (TurnSpeed > 0.f)
	{
    	SetActorRotation(FMath::RInterpConstantTo(GetActorRotation(), TargetRot, DeltaTime, TurnSpeed));
	}

	// 정면 기준 각도 계산
	const FVector ForwardDir = GetActorForwardVector().GetSafeNormal2D();
	const float DotResult = FVector::DotProduct(ForwardDir, DirToPlayer);
	const float AngleDeg = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(DotResult, -1.0f, 1.0f)));

	// 1. 공통 쿨타임이 지났으면 현재 거리/각도에 맞는 패턴 시도
	const float CurrentTime = GetWorld()->GetTimeSeconds();
	if ((CurrentTime - LastAttackTime) >= AttackCooldown)
	{
		if (TryPerformAttack(DistToPlayer, AngleDeg))
		{
			return;
		}
	}

	// 2. 공격 안 했고, 공격 정지 거리(AttackRange)보다 멀면서 추적 범위 안이면 계속 추격
	if (DistToPlayer > AttackRange && DistToPlayer <= ChaseRange)
	{
		AddMovementInput(DirToPlayer, 1.0f);
	}

	
}

bool AMonsterBase::TryPerformAttack(float DistToPlayer, float AngleDeg)
{
	if (bIsAttacking || AttackPatterns.Num() == 0)
	{
		return false;
	}

	const int32 SelectedIndex = SelectAttackPattern(DistToPlayer, AngleDeg);
	if (SelectedIndex == INDEX_NONE)
	{
		return false;
	}

	ExecuteAttackPattern(SelectedIndex);
	return true;
}

int32 AMonsterBase::SelectAttackPattern(float DistToPlayer, float AngleDeg) const
{
	const float CurrentTime = GetWorld()->GetTimeSeconds();
	TArray<int32> Candidates;
	float TotalWeight = 0.f;

	for (int32 i = 0; i < AttackPatterns.Num(); ++i)
	{
		const FMonsterAttackPattern& Pattern = AttackPatterns[i];
		if (!Pattern.Montage)
		{
			continue;
		}

		// 거리, 각도, 개별 쿨타임 검사
		if (DistToPlayer < Pattern.MinRange || DistToPlayer > Pattern.MaxRange)
		{
			continue;
		}
		if (AngleDeg > Pattern.MaxAngle)
		{
			continue;
		}
		if ((CurrentTime - Pattern.LastUsedTime) < Pattern.Cooldown)
		{
			continue;
		}

		// 부위 파괴로 봉인된 패턴 제외
		if (Pattern.RequiredPart != NAME_None)
		{
			if (const FDestructiblePart* Part = DestructibleParts.Find(Pattern.RequiredPart))
			{
				if (Part->bIsDestroyed)
				{
					continue;
				}
			}
		}

		Candidates.Add(i);
		TotalWeight += FMath::Max(Pattern.Weight, 0.f);
	}

	if (Candidates.Num() == 0)
	{
		return INDEX_NONE;
	}

	// 가중치 기반 랜덤 추첨
	float RandVal = FMath::FRandRange(0.f, TotalWeight);
	for (int32 Idx : Candidates)
	{
		RandVal -= FMath::Max(AttackPatterns[Idx].Weight, 0.f);
		if (RandVal <= 0.f)
		{
			return Idx;
		}
	}

	return Candidates.Last();
}

void AMonsterBase::ExecuteAttackPattern(int32 PatternIndex)
{
	if (!AttackPatterns.IsValidIndex(PatternIndex))
	{
		return;
	}

	FMonsterAttackPattern& Pattern = AttackPatterns[PatternIndex];
	UAnimInstance* AnimInstance = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance || !Pattern.Montage)
	{
		return;
	}

	bIsAttacking = true;
	Pattern.LastUsedTime = GetWorld()->GetTimeSeconds();

	const float Duration = AnimInstance->Montage_Play(Pattern.Montage, 1.0f);
	if (Duration > 0.f)
	{
		FOnMontageEnded EndDelegate;
		EndDelegate.BindUObject(this, &AMonsterBase::OnAttackMontageEnded);
		AnimInstance->Montage_SetEndDelegate(EndDelegate, Pattern.Montage);
	}
	else
	{
		bIsAttacking = false;
	}
}

void AMonsterBase::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	bIsAttacking = false;
	// 몽타주가 끝난 시점부터 공통 쿨타임을 재야 긴 콤보 끝난 직후 바로 다음 공격이 안 나감
	if (GetWorld())
	{
		LastAttackTime = GetWorld()->GetTimeSeconds();
	}
}

// Called to bind functionality to input
void AMonsterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

float AMonsterBase::TakeDamage(float DamageAmount,FDamageEvent const& DamageEvent,AController* EventInstigator,AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount,DamageEvent,EventInstigator,DamageCauser);
	UE_LOG(LogTemp,Warning,TEXT("HIT"));
	if(ActualDamage <= 0.f || CurrentHealth <= 0.f)
	{
		return 0.f;
	}

	CurrentHealth -= ActualDamage; //take damage to monster's health
	FName HitBoneName = NAME_None;

	//update boss' health bar
	if (BossHUDWidget != nullptr)
	{
		BossHUDWidget->UpdateBossHP(CurrentHealth, MaxHealth);
	}

	//if the type of attack is point like point of sword
	if(DamageEvent.IsOfType(FPointDamageEvent::ClassID))
	{
		FPointDamageEvent* PointDamageEvent = (FPointDamageEvent*)&DamageEvent;
		HitBoneName = PointDamageEvent->HitInfo.BoneName;
	}
	//else if the type of attack is area damage like swing of sword
	else if(DamageEvent.IsOfType(FRadialDamageEvent::ClassID))
	{
		FRadialDamageEvent* RadialDamageEvent = (FRadialDamageEvent*)&DamageEvent;
		if(RadialDamageEvent->ComponentHits.Num() > 0)
		{
			//get first hitted place
			HitBoneName = RadialDamageEvent->ComponentHits[0].BoneName;
		}
	}
	// 1. 맞은 본이 DestructibleParts에 없으면 부모 본을 타고 올라가며 대표 부위 찾기
	// (예: foot_l -> calf_l -> thigh_l 순서로 탐색)
	if (HitBoneName != NAME_None && GetMesh())
	{
		FName CurrentBone = HitBoneName;
		while (CurrentBone != NAME_None && !DestructibleParts.Contains(CurrentBone))
		{
			CurrentBone = GetMesh()->GetParentBone(CurrentBone);
		}

		// 상위 부모 중 DestructibleParts에 등록된 본을 찾았다면 해당 본으로 교체
		if (CurrentBone != NAME_None)
		{
			HitBoneName = CurrentBone;
		}
	}

	if(HitBoneName != NAME_None && DestructibleParts.Contains(HitBoneName))
	{
		FDestructiblePart& Part = DestructibleParts[HitBoneName];

		if(!Part.bIsDestroyed)
		{
			Part.CurrentHealth -= ActualDamage;

			if(Part.CurrentHealth <= 0.f)
			{
				Part.CurrentHealth = 0.f;
				Part.bIsDestroyed = true;

				UE_LOG(LogTemp,Warning,TEXT("part broken : %s"),*HitBoneName.ToString());

				if (GetMesh())
				{
					GetMesh()->HideBoneByName(HitBoneName, EPhysBodyOp::PBO_Term);

					// 파괴된 본(또는 그 하위 본)의 소켓에 붙어 있는 무기 컴포넌트 찾기
					TArray<USceneComponent*> AttachedChildren = GetMesh()->GetAttachChildren();
					for (USceneComponent* Child : AttachedChildren)
					{
						if (!Child)
						{
							continue;
						}

						// 자식 컴포넌트가 붙어 있는 소켓(예: weapon_r)의 실제 부모 본 이름 가져오기
						const FName AttachedSocket = Child->GetAttachSocketName();
						const FName SocketBone = GetMesh()->GetSocketBoneName(AttachedSocket);

						// 파괴된 본 자신이거나 그 하위 본에 붙어 있는 무기라면 처리
						if (SocketBone == HitBoneName || GetMesh()->BoneIsChildOf(SocketBone, HitBoneName))
						{
							// [옵션 1] 깔끔하게 즉시 숨기기
							Child->SetVisibility(false, true);
							if (UPrimitiveComponent* PrimComp = Cast<UPrimitiveComponent>(Child))
							{
								PrimComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
							}

							/* [옵션 2] 숨기는 대신 바닥으로 툭 떨어뜨리기 (연출용, 원하면 옵션 1 대신 사용)
							Child->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
							if (UPrimitiveComponent* PrimComp = Cast<UPrimitiveComponent>(Child))
							{
								PrimComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
								PrimComp->SetSimulatePhysics(true);
							}
							*/
						}
					}
				}

				OnPartDestroyed(HitBoneName);
			}

		}
	}

	if (CurrentHealth <= 0.f && !bIsDead)
	{
		Die();
	}

	return ActualDamage;

}


void AMonsterBase::Die()
{
	if (bIsDead)
	{
		return;
	}
	bIsDead = true;
	bIsAttacking = false;
	HideBossHUD();

	UE_LOG(LogTemp, Warning, TEXT("Monster Died!"));

	// 1. 진행 중인 공격 몽타주 및 이동 정지
	if (UAnimInstance* AnimInstance = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr)
	{
		AnimInstance->StopAllMontages(0.2f);
	}
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
		MoveComp->DisableMovement();
	}

	// 2. 캡슐 콜리전 비활성화 (죽은 몬스터에 플레이어가 걸리지 않도록)
	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	// 3. 래그돌 켜기 전에 부착된 자식 컴포넌트(무기 등) 콜리전 비활성화
	if (GetMesh())
	{
		TArray<USceneComponent*> AttachedChildren = GetMesh()->GetAttachChildren();
		for (USceneComponent* Child : AttachedChildren)
		{
			if (UPrimitiveComponent* PrimComp = Cast<UPrimitiveComponent>(Child))
			{
				PrimComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			}
		}

		GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
		GetMesh()->SetSimulatePhysics(true);
		GetMesh()->SetPhysicsLinearVelocity(FVector::ZeroVector);
	}

	// 3. 사망 연출 (사망 애니메이션이 없다면 래그돌로 바닥에 쓰러뜨리기)
	if (GetMesh())
	{
		GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
		GetMesh()->SetSimulatePhysics(true);
	}

	// 4. 소재/아이템 드롭 스폰
	GrantLootToPlayer();

	// 5. 블루프린트 이벤트 호출 (드롭 테이블, 이펙트, 사운드 확장용)
	OnMonsterDied();

	// 6. 5초 뒤 자동으로 Destroy() 호출되도록 수명 설정
	SetLifeSpan(5.0f);
}

void AMonsterBase::ShowBossHUD()
{
	if (!bIsBoss || bIsDead || BossHUDClass == nullptr) return;

	// create bossHUD
	if (BossHUDWidget == nullptr)
	{
		BossHUDWidget = CreateWidget<UBossHUDWidget>(GetWorld(), BossHUDClass);
	}

	//fix HUD on ViewPort
	if (BossHUDWidget != nullptr && !BossHUDWidget->IsInViewport())
	{
		BossHUDWidget->InitBossInfo(BossName, CurrentHealth, MaxHealth);
		BossHUDWidget->AddToViewport(5);
		bIsHUD = true;
	}
}

void AMonsterBase::HideBossHUD()
{
	//remove bossHUD
	if (BossHUDWidget != nullptr && BossHUDWidget->IsInViewport())
	{
		BossHUDWidget->RemoveFromParent();
		bIsHUD = false;
	}
}

void AMonsterBase::GrantLootToPlayer()
{
	if (DropLootClasses.Num() == 0 || GetWorld() == nullptr)
	{
		return;
	}

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (PlayerPawn == nullptr)
	{
		return;
	}

	ULootInventory* LootInv = PlayerPawn->FindComponentByClass<ULootInventory>();
	if (LootInv == nullptr)
	{
		return;
	}

	TArray<TSubclassOf<ULootItem>> RolledLootClasses;

	for (const TSubclassOf<ULootItem>& LootClass : DropLootClasses)
	{
		if (LootClass == nullptr)
		{
			continue;
		}

		// Read MinDropCount / MaxDropCount from CDO without spawning unnecessary objects
		const ULootItem* DefaultLoot = LootClass.GetDefaultObject();
		if (DefaultLoot == nullptr)
		{
			continue;
		}

		const int32 DropCount = DefaultLoot->RollRandomDropCount();
		for (int32 i = 0; i < DropCount; ++i)
		{
			RolledLootClasses.Add(LootClass);
		}
	}

	if (RolledLootClasses.Num() > 0)
	{
		// Evaluate existing inventory + all incoming drops together via Knapsack if overflowing
		LootInv->AddLootItemsByClassBatch(RolledLootClasses);
	}
}

void AMonsterBase::ThrowProjectile_Implementation(TSubclassOf<AMonsterProjectile> ProjectileClass, FName SocketName)
{
	if (!ProjectileClass || !GetWorld())
	{
		return;
	}

	FVector SpawnLoc = GetMesh()->DoesSocketExist(SocketName)
		? GetMesh()->GetSocketLocation(SocketName)
		: GetActorLocation() + GetActorForwardVector() * 100.f;

	// 기존에 타겟 플레이어 캐싱해 둔 변수 있으면 그걸로 바꿔 써도 됨
	AActor* Target = UGameplayStatics::GetPlayerPawn(this, 0);

	FRotator SpawnRot = Target
		? (Target->GetActorLocation() - SpawnLoc).Rotation()
		: GetActorRotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (AMonsterProjectile* Proj = GetWorld()->SpawnActor<AMonsterProjectile>(ProjectileClass, SpawnLoc, SpawnRot, SpawnParams))
	{
		Proj->InitProjectile(Target);
	}
}