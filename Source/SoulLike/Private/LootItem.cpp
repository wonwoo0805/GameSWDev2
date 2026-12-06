// Fill out your copyright notice in the Description page of Project Settings.

#include "LootItem.h"
#include "Math/UnrealMathUtility.h"

ULootItem::ULootItem()
{
	ItemWeight = 1;
	ItemValue = 100;
}

float ULootItem::GetValuePerWeight() const
{
	return (ItemWeight > 0) ? (static_cast<float>(ItemValue) / static_cast<float>(ItemWeight)) : 0.0f;
}

void ULootItem::SetLootStats(int32 InWeight, int32 InValue)
{
	ItemWeight = FMath::Max(1, InWeight);
	ItemValue = FMath::Max(0, InValue);
}

int32 ULootItem::RollRandomDropCount() const
{
	const int32 SafeMin = FMath::Max(0, MinDropCount);
	const int32 SafeMax = FMath::Max(SafeMin, MaxDropCount);
	return FMath::RandRange(SafeMin, SafeMax);
}