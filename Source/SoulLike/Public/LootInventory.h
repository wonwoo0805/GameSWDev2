// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LootInventory.generated.h"

class ULootItem;

USTRUCT(BlueprintType)
struct FLootRecommendationResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Loot|Knapsack")
	TArray<TObjectPtr<ULootItem>> RecommendedItems;

	UPROPERTY(BlueprintReadOnly, Category = "Loot|Knapsack")
	int32 TotalWeight = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Loot|Knapsack")
	int32 TotalValue = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLootInventoryChanged);

/**
 * Dedicated material/boss-loot inventory (separate from the potion quick-slot Inventory).
 * Max 10 slots, weight limit, 4 textbook sorting algorithms, and 0/1 Knapsack approximation.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SOULLIKE_API ULootInventory : public UActorComponent
{
	GENERATED_BODY()

public:
	ULootInventory();

	UPROPERTY(BlueprintAssignable, Category = "Loot|Event")
	FOnLootInventoryChanged OnLootInventoryChanged;

	// Adds a material loot item if within MaxSlots (10) and MaxWeightLimit
	UFUNCTION(BlueprintCallable, Category = "Loot|Inventory")
	bool AddLootItem(ULootItem* NewLoot);

	// Spawns a ULootItem instance from class and adds it to the loot inventory
	UFUNCTION(BlueprintCallable, Category = "Loot|Inventory")
	bool AddLootItemByClass(TSubclassOf<ULootItem> LootClass);

	UFUNCTION(BlueprintCallable, Category = "Loot|Inventory")
	void AddLootItemsByClassBatch(const TArray<TSubclassOf<ULootItem>>& IncomingClasses);

	UFUNCTION(BlueprintCallable, Category = "Loot|Inventory")
	bool RemoveLootItemAt(int32 Index);

	UFUNCTION(BlueprintPure, Category = "Loot|Inventory")
	const TArray<ULootItem*>& GetLootItems() const { return LootItems; }

	UFUNCTION(BlueprintPure, Category = "Loot|Inventory")
	int32 GetCurrentTotalWeight() const;

	UFUNCTION(BlueprintPure, Category = "Loot|Inventory")
	int32 GetCurrentTotalValue() const;

	UFUNCTION(BlueprintPure, Category = "Loot|Inventory")
	int32 GetMaxSlots() const { return MaxSlots; }

	UFUNCTION(BlueprintPure, Category = "Loot|Inventory")
	int32 GetMaxWeightLimit() const { return MaxWeightLimit; }

	// 1. Weight Ascending -> Quick Sort
	UFUNCTION(BlueprintCallable, Category = "Loot|Sort")
	void SortByWeightAscending_QuickSort();

	// 2. Weight Descending -> Merge Sort
	UFUNCTION(BlueprintCallable, Category = "Loot|Sort")
	void SortByWeightDescending_MergeSort();

	// 3. Value Ascending -> LSD Radix Sort
	UFUNCTION(BlueprintCallable, Category = "Loot|Sort")
	void SortByValueAscending_RadixSort();

	// 4. Value Descending -> Insertion Sort
	UFUNCTION(BlueprintCallable, Category = "Loot|Sort")
	void SortByValueDescending_InsertionSort();

	// 5. 0/1 Knapsack 2-Approximation (Greedy by Value/Weight ratio vs Best Single Item)
	// Pass CandidateItems (e.g., dropped boss loot pool + current inventory) and TargetWeightLimit (<= 0 uses MaxWeightLimit)
	UFUNCTION(BlueprintCallable, Category = "Loot|Knapsack")
	FLootRecommendationResult GetRecommendedCombination(const TArray<ULootItem*>& CandidateItems, int32 TargetWeightLimit = -1) const;

	// Convenience wrapper that runs Knapsack approximation on the items currently inside this inventory
	UFUNCTION(BlueprintCallable, Category = "Loot|Knapsack")
	FLootRecommendationResult GetRecommendedFromCurrentInventory(int32 TargetWeightLimit = -1) const;

protected:
	// Maximum 10 material slots
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Loot|Config", meta = (ClampMin = "1"))
	int32 MaxSlots = 10;

	// Maximum weight capacity of the loot bag
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot|Config", meta = (ClampMin = "1"))
	int32 MaxWeightLimit = 50;

	// Material-only storage (excludes UUsableItem potions by type)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Loot|Inventory")
	TArray<ULootItem*> LootItems;

private:
	// Quick Sort helpers (Weight Ascending)
	void QuickSortWeightAsc(TArray<ULootItem*>& Arr, int32 Low, int32 High);
	int32 PartitionWeightAsc(TArray<ULootItem*>& Arr, int32 Low, int32 High);

	// Merge Sort helpers (Weight Descending)
	void MergeSortWeightDesc(TArray<ULootItem*>& Arr, int32 Left, int32 Right);
	void MergeWeightDesc(TArray<ULootItem*>& Arr, int32 Left, int32 Mid, int32 Right);

	// Radix Sort helper (Value Ascending, base 10)
	void CountingSortByDigit(TArray<ULootItem*>& Arr, int32 Exp);

	TArray<ULootItem*> SolveOverflowKnapsack(const TArray<ULootItem*>& CandidatePool) const;
};