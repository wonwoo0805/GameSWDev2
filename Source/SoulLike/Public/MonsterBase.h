// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MonsterBase.generated.h"

USTRUCT(BlueprintType)
struct FDestructiblePart
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Part")
    FName BoneName; // name of hitted bone "head", "left_arm"

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Part")
    float MaxHealth;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Part")
    float CurrentHealth;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Part")
    bool bIsDestroyed;

    // defalut constructer
    FDestructiblePart()
    {
        //MaxHealth = 100.f;
        CurrentHealth = MaxHealth;
        bIsDestroyed = false;
    }
};


USTRUCT(BlueprintType)
struct FMonsterAttackPattern
{
	GENERATED_BODY()

	// 에디터에서 알아보기 편하게 붙이는 이름 (예: RightSwing, Slam, Backhand)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pattern")
	FName PatternName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pattern")
	TObjectPtr<UAnimMontage> Montage = nullptr;

	// 이 패턴이 나가는 거리 구간 (돌진기면 Min 400 ~ Max 800 식으로 분리 가능)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pattern")
	float MinRange = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pattern")
	float MaxRange = 400.f;

	// 허용 각도 (정면 공격은 35~45, 뒤잡기 견제기면 180으로 세팅)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pattern")
	float MaxAngle = 40.f;

	// 이 패턴 자체의 개별 쿨타임
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pattern")
	float Cooldown = 3.0f;

	// 가중치 (높을수록 자주 뽑힘)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pattern", meta = (ClampMin = "0.1"))
	float Weight = 1.0f;

	// 필요한 부위 이름 (DestructibleParts 키와 동일하게 입력. 부파되면 패턴 봉인, 비워두면 무관)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pattern")
	FName RequiredPart = NAME_None;

	// 런타임 개별 쿨타임 체크용 (에디터엔 안 띄움)
	float LastUsedTime = -100.f;
};



UCLASS()
class SOULLIKE_API AMonsterBase : public ACharacter
{
	GENERATED_BODY()

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
    float LastAttackTime = -100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI|Boss")
	bool bIsBoss = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI|Boss")
	FText BossName = FText::FromString(TEXT("Boss"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI|Boss")
	TSubclassOf<class UBossHUDWidget> BossHUDClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Boss")
	TObjectPtr<class UBossHUDWidget> BossHUDWidget;

	bool bIsHUD = false;

	// 몽타주 종료 시 호출될 콜백
	UFUNCTION()
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	int32 SelectAttackPattern(float DistToPlayer, float AngleDeg) const;
	void ExecuteAttackPattern(int32 PatternIndex);

	void ShowBossHUD();
	void HideBossHUD();
	void GrantLootToPlayer();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
    // 몬스터 기본 공격력
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackDamage = 20.f;

	// 공격 사거리 (이 거리 안으로 플레이어가 오면 공격 시도)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackRange = 250.f;


	// 현재 공격 모션 재생 중인지 여부
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	bool bIsAttacking = false;

	

	// 플레이어를 발견하고 쳐다보기 시작하는 거리
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float DetectRange = 1200.f;

	// 본격적으로 추적을 시작하는 거리 (DetectRange보다 작고 AttackRange보다 커야 함)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float ChaseRange = 700.f;

	// 추적 시 이동 속도
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float ChaseSpeed = 300.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	bool bIsDead = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float TurnSpeed = 120.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drop|Loot")
	TArray<TSubclassOf<class ULootItem>> DropLootClasses;

	// 사망 처리 함수
	UFUNCTION(BlueprintCallable, Category = "Combat")
	virtual void Die();

	// 블루프린트에서 추가 연출(사운드, 파티클, 다중 드롭 테이블 등)을 붙일 때 사용
	UFUNCTION(BlueprintImplementableEvent, Category = "Combat")
	void OnMonsterDied();

	//----------------------------------------------------
	// Sets default values for this character's properties
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Status")
	float MaxHealth;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Status")
	float CurrentHealth;

	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category = "Destruction")
	TMap<FName,FDestructiblePart> DestructibleParts;

	virtual float TakeDamage(float DamageAmount,struct FDamageEvent const& DamageEvent,class AController* EventInstigator,AActor* DamageCauser) override;
	
	AMonsterBase();
    UFUNCTION(BlueprintImplementableEvent, Category = "Destructible")
	void OnPartDestroyed(FName BrokenBoneName);


	// 패턴 목록 (스톤골렘 BP에서 원하는 만큼 추가)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TArray<FMonsterAttackPattern> AttackPatterns;

	// 공격 끝나고 다음 공격까지 최소 숨 돌리는 시간 (공통 쿨타임)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackCooldown = 1.5f;

	// 조건 맞는 패턴 골라서 실행 (성공하면 true)
	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool TryPerformAttack(float DistToPlayer, float AngleDeg);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	void ThrowProjectile(TSubclassOf<class AMonsterProjectile> ProjectileClass, FName SocketName);
	virtual void ThrowProjectile_Implementation(TSubclassOf<class AMonsterProjectile> ProjectileClass, FName SocketName);
};
