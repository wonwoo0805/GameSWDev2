// Fill out your copyright notice in the Description page of Project Settings.

#include "SoulGameInstance.h"
#include "LootInventory.h"
#include "LootItem.h"

void USoulGameInstance::SaveLoot(ULootInventory* Inventory)
{
	if (!Inventory) return;

	SavedLoot.Reset();
	for (ULootItem* Item : Inventory->GetLootItems())
	{
		if (!Item) continue;

		FSavedLoot Data;
		Data.ItemClass = Item->GetClass();
		Data.Weight = Item->GetItemWeight();
		Data.Value = Item->GetItemValue();
		SavedLoot.Add(Data);
	}
}

void USoulGameInstance::LoadLoot(ULootInventory* Inventory)
{
	if (!Inventory) return;

	for (const FSavedLoot& Data : SavedLoot)
	{
		if (!Data.ItemClass) continue;

		ULootItem* Item = NewObject<ULootItem>(Inventory, Data.ItemClass);
		Item->SetLootStats(Data.Weight, Data.Value);
		Inventory->AddLootItem(Item);
	}
}

void USoulGameInstance::ResetProgress()
{
	RespawnTransform = FTransform::Identity;
	bHasRespawnPoint = false;
	KilledBosses.Reset();
	SavedLoot.Reset();
}
