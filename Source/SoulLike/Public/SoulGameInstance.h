// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "SoulGameInstance.generated.h"

class ULootItem;
class ULootInventory;

USTRUCT(BlueprintType)
struct FSavedLoot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TSubclassOf<ULootItem> ItemClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int32 Weight = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int32 Value = 0;
};

UCLASS()
class SOULLIKE_API USoulGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FTransform RespawnTransform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	bool bHasRespawnPoint = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TArray<FName> KilledBosses;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TArray<FSavedLoot> SavedLoot;

	UFUNCTION(BlueprintCallable, Category = "Save")
	void SaveLoot(ULootInventory* Inventory);

	UFUNCTION(BlueprintCallable, Category = "Save")
	void LoadLoot(ULootInventory* Inventory);

	// 메인메뉴 가면 버려
	UFUNCTION(BlueprintCallable, Category = "Save")
	void ResetProgress();
};