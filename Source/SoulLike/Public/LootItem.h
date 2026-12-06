// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemObject.h"
#include "LootItem.generated.h"

/**
 * Monster/Boss drop material item (separate from UUsableItem potions).
 * Stores integer Weight and Value for sorting algorithms and Knapsack approximation.
 */
UCLASS(Blueprintable)
class SOULLIKE_API ULootItem : public UItemObject
{
	GENERATED_BODY()

public:
	ULootItem();

	UFUNCTION(BlueprintPure, Category = "Loot")
	int32 GetItemWeight() const { return ItemWeight; }

	UFUNCTION(BlueprintPure, Category = "Loot")
	int32 GetItemValue() const { return ItemValue; }

	UFUNCTION(BlueprintPure, Category = "Loot")
	float GetValuePerWeight() const;

	UFUNCTION(BlueprintCallable, Category = "Loot")
	void SetLootStats(int32 InWeight, int32 InValue);

	UFUNCTION(BlueprintPure, Category = "Loot|Drop")
	int32 GetMinDropCount() const { return MinDropCount; }

	UFUNCTION(BlueprintPure, Category = "Loot|Drop")
	int32 GetMaxDropCount() const { return MaxDropCount; }

	UFUNCTION(BlueprintPure, Category = "Loot|Drop")
	int32 RollRandomDropCount() const;

protected:
	// Weight of this material item (must be >= 1)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot Data", meta = (ClampMin = "1"))
	int32 ItemWeight = 1;

	// Monetary or crafting value of this material item (must be >= 0 for Radix Sort)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot Data", meta = (ClampMin = "0"))
	int32 ItemValue = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot Data|Drop", meta = (ClampMin = "0"))
	int32 MinDropCount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot Data|Drop", meta = (ClampMin = "0"))
	int32 MaxDropCount = 3;
};