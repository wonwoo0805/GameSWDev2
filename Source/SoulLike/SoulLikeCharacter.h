// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Skill.h"
#include "SoulLikeCharacter.generated.h"

class UItemObject;
class UUsableItem;

UCLASS()
class SOULLIKE_API ASoulLikeCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASoulLikeCharacter();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Health = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxStamina = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Stamina = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxMana = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Mana = 50.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Attack = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float StaminaRegen = 5.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float WalkSpeed = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SprintSpeed = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	int32 ComboCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bIsAttacking = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bCanCombo = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bCanDodgeCancel = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bIsDodging = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bIsDead = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	bool bIsUsingItem = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	TArray<FSwordSkill> Skills;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	int32 SkillIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float SkillDuration = 30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	EElement CurrentElement = EElement::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	TObjectPtr<UNiagaraSystem> ActiveTrail = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float EnchantScale = 1.f;

	UPROPERTY(BlueprintReadOnly, Category = "Item")
	int CenterSlotIndex;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TArray<TObjectPtr<UUsableItem>> Inventory;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory|Setup")
	TSubclassOf<UUsableItem> Slot0_ItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory|Setup")
	TSubclassOf<UUsableItem> Slot1_ItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory|Setup")
	TSubclassOf<UUsableItem> Slot2_ItemClass;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void ChangeCenterSlot(int32 Direction);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void UseCurrentItem();

	// Function to bind to IA_Pause (Started)
	UFUNCTION(BlueprintCallable, Category = "UI")
	void TogglePauseMenu();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ToggleLootMenu();

	UFUNCTION(BlueprintCallable, Category = "Player Stat")
	void HealHP(float Amount);
	
	UFUNCTION(BlueprintCallable, Category = "Player Stat")
	void RestoreMP(float Amount);
	
	UFUNCTION(BlueprintCallable, Category = "Player Stat")
	void StartRegenHP(float AmountPerSecond, int32 DurationSeconds);

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "LockOn")
	TObjectPtr<AActor> LockTarget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LockOn")
	float LockRange = 2500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LockOn")
	float LockAngle = 45.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LockOn")
	float LockInterpSpeed = 10.f;

	UFUNCTION(BlueprintCallable, Category = "LockOn")
	AActor* FindLockTarget();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LockOn")
	float LockPitchMin = -30.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LockOn")
	float LockPitchMax = 0.f;

	UFUNCTION(BlueprintCallable, Category = "LockOn")
	void ToggleLockOn();

	UFUNCTION(BlueprintCallable, Category = "LockOn")
	void ClearLockOn();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SavePoint")
	TObjectPtr<AActor> NearbySavePoint;

	UFUNCTION(BlueprintCallable, Category = "SavePoint")
	void RestAtSavePoint();
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void UpdateLockOn(float DeltaTime);

	FTimerHandle RegenTimerHandle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<class UPlayerWidget> PlayerWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<class UPlayerWidget> PlayerWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<class UESCWidget> PauseMenuClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<class UESCWidget> PauseMenuWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	TSubclassOf<class ULootInventoryWidget> LootMenuClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<class ULootInventoryWidget> LootMenuWidget;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
};
