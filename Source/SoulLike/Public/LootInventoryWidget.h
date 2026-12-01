// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LootInventory.h"
#include "LootInventoryWidget.generated.h"

class UButton;
class UTextBlock;
class ULootItem;

/**
 * UI Widget for viewing boss/monster material inventory, triggering the 4 sort algorithms,
 * and displaying the 0/1 Knapsack recommended combination.
 */
UCLASS()
class SOULLIKE_API ULootInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// Connects this widget to the character's ULootInventoryComponent
	UFUNCTION(BlueprintCallable, Category = "UI|Loot")
	void InitLootWidget(ULootInventory* InLootComponent);

	// Opens or closes the loot inventory screen with mouse cursor toggle
	UFUNCTION(BlueprintCallable, Category = "UI|Loot")
	void ToggleLootWidget();

	UFUNCTION(BlueprintCallable, Category = "UI|Loot")
	void RefreshLootUI();

protected:
	virtual void NativeConstruct() override;

	// Implement in WBP_LootInventory to populate your 10 slot images/texts cleanly in Designer
	UFUNCTION(BlueprintImplementableEvent, Category = "UI|Loot")
	void OnRefreshLootSlotsBP(const TArray<ULootItem*>& Items, int32 CurrentWeight, int32 MaxWeight);

	// Implement in WBP_LootInventory to highlight or list the Knapsack recommended items
	UFUNCTION(BlueprintImplementableEvent, Category = "UI|Loot")
	void OnShowRecommendationBP(const FLootRecommendationResult& Recommendation);

	UPROPERTY(BlueprintReadOnly, Category = "UI|Loot")
	TObjectPtr<ULootInventory> LootComponent;

	// Optional header texts
	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* WeightStatusText;

	UPROPERTY(meta = (BindWidgetOptional))
	UTextBlock* SlotCountText;

	// 4 Sort buttons + 1 Knapsack Recommend button
	UPROPERTY(meta = (BindWidgetOptional))
	UButton* Btn_SortWeightAsc;

	UPROPERTY(meta = (BindWidgetOptional))
	UButton* Btn_SortWeightDesc;

	UPROPERTY(meta = (BindWidgetOptional))
	UButton* Btn_SortValueAsc;

	UPROPERTY(meta = (BindWidgetOptional))
	UButton* Btn_SortValueDesc;

	UPROPERTY(meta = (BindWidgetOptional))
	UButton* Btn_Recommend;

	UFUNCTION()
	void HandleSortWeightAsc();

	UFUNCTION()
	void HandleSortWeightDesc();

	UFUNCTION()
	void HandleSortValueAsc();

	UFUNCTION()
	void HandleSortValueDesc();

	UFUNCTION()
	void HandleRecommendClicked();
};