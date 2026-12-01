// Fill out your copyright notice in the Description page of Project Settings.

#include "LootInventoryWidget.h"
#include "LootItem.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void ULootInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (Btn_SortWeightAsc)
	{
		Btn_SortWeightAsc->OnClicked.RemoveDynamic(this, &ULootInventoryWidget::HandleSortWeightAsc);
		Btn_SortWeightAsc->OnClicked.AddDynamic(this, &ULootInventoryWidget::HandleSortWeightAsc);
	}
	if (Btn_SortWeightDesc)
	{
		Btn_SortWeightDesc->OnClicked.RemoveDynamic(this, &ULootInventoryWidget::HandleSortWeightDesc);
		Btn_SortWeightDesc->OnClicked.AddDynamic(this, &ULootInventoryWidget::HandleSortWeightDesc);
	}
	if (Btn_SortValueAsc)
	{
		Btn_SortValueAsc->OnClicked.RemoveDynamic(this, &ULootInventoryWidget::HandleSortValueAsc);
		Btn_SortValueAsc->OnClicked.AddDynamic(this, &ULootInventoryWidget::HandleSortValueAsc);
	}
	if (Btn_SortValueDesc)
	{
		Btn_SortValueDesc->OnClicked.RemoveDynamic(this, &ULootInventoryWidget::HandleSortValueDesc);
		Btn_SortValueDesc->OnClicked.AddDynamic(this, &ULootInventoryWidget::HandleSortValueDesc);
	}
	if (Btn_Recommend)
	{
		Btn_Recommend->OnClicked.RemoveDynamic(this, &ULootInventoryWidget::HandleRecommendClicked);
		Btn_Recommend->OnClicked.AddDynamic(this, &ULootInventoryWidget::HandleRecommendClicked);
	}
}

void ULootInventoryWidget::InitLootWidget(ULootInventory* InLootComponent)
{
	if (LootComponent)
	{
		LootComponent->OnLootInventoryChanged.RemoveDynamic(this, &ULootInventoryWidget::RefreshLootUI);
	}

	LootComponent = InLootComponent;

	if (LootComponent)
	{
		LootComponent->OnLootInventoryChanged.AddDynamic(this, &ULootInventoryWidget::RefreshLootUI);
		RefreshLootUI();
	}
}

void ULootInventoryWidget::ToggleLootWidget()
{
	APlayerController* PC = GetOwningPlayer();
	if (!PC)
	{
		PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	}
	if (!PC) return;

	if (IsInViewport())
	{
		RemoveFromParent();
		PC->bShowMouseCursor = false;
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
	}
	else
	{
		AddToViewport(8);
		RefreshLootUI();
		PC->bShowMouseCursor = true;
		FInputModeGameAndUI InputMode;
		InputMode.SetWidgetToFocus(TakeWidget());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
	}
}

void ULootInventoryWidget::RefreshLootUI()
{
	if (!LootComponent) return;

	const TArray<ULootItem*>& Items = LootComponent->GetLootItems();
	const int32 CurrentW = LootComponent->GetCurrentTotalWeight();
	const int32 MaxW = LootComponent->GetMaxWeightLimit();

	if (WeightStatusText)
	{
		WeightStatusText->SetText(FText::FromString(FString::Printf(TEXT("Weight: %d / %d"), CurrentW, MaxW)));
	}
	if (SlotCountText)
	{
		SlotCountText->SetText(FText::FromString(FString::Printf(TEXT("Slots: %d / %d"), Items.Num(), LootComponent->GetMaxSlots())));
	}

	OnRefreshLootSlotsBP(Items, CurrentW, MaxW);
}

void ULootInventoryWidget::HandleSortWeightAsc()
{
	if (LootComponent)
	{
		LootComponent->SortByWeightAscending_QuickSort();
	}
}

void ULootInventoryWidget::HandleSortWeightDesc()
{
	if (LootComponent)
	{
		LootComponent->SortByWeightDescending_MergeSort();
	}
}

void ULootInventoryWidget::HandleSortValueAsc()
{
	if (LootComponent)
	{
		LootComponent->SortByValueAscending_RadixSort();
	}
}

void ULootInventoryWidget::HandleSortValueDesc()
{
	if (LootComponent)
	{
		LootComponent->SortByValueDescending_InsertionSort();
	}
}

void ULootInventoryWidget::HandleRecommendClicked()
{
	if (LootComponent)
	{
		const FLootRecommendationResult Result = LootComponent->GetRecommendedFromCurrentInventory();
		OnShowRecommendationBP(Result);
	}
}