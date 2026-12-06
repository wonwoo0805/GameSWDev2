// Fill out your copyright notice in the Description page of Project Settings.

#include "LootInventory.h"
#include "LootItem.h"

ULootInventory::ULootInventory()
{
	PrimaryComponentTick.bCanEverTick = false;
}

/*------------------------------------------------------------------*/
// [Modified Code] Non-stacking (1 item per slot) + automatic Knapsack on overflow
bool ULootInventory::AddLootItem(ULootItem* NewLoot)
{
	if (NewLoot == nullptr)
	{
		return false;
	}

	// If the new item fits within both MaxSlots and MaxWeightLimit, add it directly
	if (LootItems.Num() < MaxSlots && (GetCurrentTotalWeight() + NewLoot->GetItemWeight()) <= MaxWeightLimit)
	{
		LootItems.Add(NewLoot);
		OnLootInventoryChanged.Broadcast();
		return true;
	}

	// Otherwise, evaluate existing items + NewLoot via Knapsack to maximize total Value
	TArray<ULootItem*> CandidatePool = LootItems;
	CandidatePool.Add(NewLoot);

	LootItems = SolveOverflowKnapsack(CandidatePool);
	OnLootInventoryChanged.Broadcast();

	// Returns true if NewLoot was kept in the optimal combination
	return LootItems.Contains(NewLoot);
}
/*------------------------------------------------------------------*/

bool ULootInventory::AddLootItemByClass(TSubclassOf<ULootItem> LootClass)
{
	if (LootClass == nullptr)
	{
		return false;
	}

	ULootItem* NewItem = NewObject<ULootItem>(this, LootClass);
	return AddLootItem(NewItem);
}

/*------------------------------------------------------------------*/
// [Added Code] Batch-add incoming loot drops and run Knapsack across all items if overflowing
void ULootInventory::AddLootItemsByClassBatch(const TArray<TSubclassOf<ULootItem>>& IncomingClasses)
{
	if (IncomingClasses.Num() == 0)
	{
		return;
	}

	TArray<ULootItem*> CandidatePool = LootItems;
	int32 TotalCandidateWeight = GetCurrentTotalWeight();

	for (const TSubclassOf<ULootItem>& LootClass : IncomingClasses)
	{
		if (LootClass == nullptr)
		{
			continue;
		}

		ULootItem* NewItem = NewObject<ULootItem>(this, LootClass);
		if (NewItem != nullptr)
		{
			CandidatePool.Add(NewItem);
			TotalCandidateWeight += FMath::Max(1, NewItem->GetItemWeight());
		}
	}

	if (CandidatePool.Num() <= MaxSlots && TotalCandidateWeight <= MaxWeightLimit)
	{
		// Everything fits without overflow
		LootItems = MoveTemp(CandidatePool);
	}
	else
	{
		// Overflow detected: keep the combination with maximum total Value and discard the rest
		LootItems = SolveOverflowKnapsack(CandidatePool);
	}

	OnLootInventoryChanged.Broadcast();
}

// Exact 0/1 Knapsack DP constrained by both MaxSlots (K) and MaxWeightLimit (W)
TArray<ULootItem*> ULootInventory::SolveOverflowKnapsack(const TArray<ULootItem*>& CandidatePool) const
{
	TArray<ULootItem*> ValidItems;
	int32 TotalCandidateWeight = 0;

	for (ULootItem* Item : CandidatePool)
	{
		if (Item == nullptr)
		{
			continue;
		}

		const int32 ItemW = FMath::Max(1, Item->GetItemWeight());
		if (ItemW <= MaxWeightLimit)
		{
			ValidItems.Add(Item);
			TotalCandidateWeight += ItemW;
		}
	}

	const int32 N = ValidItems.Num();
	if (N == 0 || MaxSlots <= 0 || MaxWeightLimit <= 0)
	{
		return TArray<ULootItem*>();
	}

	const int32 K = FMath::Min(MaxSlots, N);
	const int32 EffectiveW = FMath::Min(MaxWeightLimit, TotalCandidateWeight);

	const int32 StrideW = EffectiveW + 1;
	const int32 StrideK = (K + 1) * StrideW;

	// DP[k][w] = maximum total Value using at most k slots and at most w weight
	TArray<int32> DP;
	DP.SetNumZeroed(StrideK);

	// Take[i][k][w] = 1 if ValidItems[i] was chosen for state (k, w)
	TArray<uint8> Take;
	Take.SetNumZeroed(N * StrideK);

	for (int32 i = 0; i < N; ++i)
	{
		const int32 ItemW = FMath::Max(1, ValidItems[i]->GetItemWeight());
		const int32 ItemV = FMath::Max(0, ValidItems[i]->GetItemValue());

		for (int32 k = K; k >= 1; --k)
		{
			for (int32 w = EffectiveW; w >= ItemW; --w)
			{
				const int32 PrevVal = DP[(k - 1) * StrideW + (w - ItemW)];
				const int32 CandidateVal = PrevVal + ItemV;
				const int32 CurrIdx = k * StrideW + w;

				if (CandidateVal > DP[CurrIdx])
				{
					DP[CurrIdx] = CandidateVal;
					Take[i * StrideK + CurrIdx] = 1;
				}
			}
		}
	}

	// Backtrack to collect the optimal subset of items
	TArray<ULootItem*> SelectedItems;
	SelectedItems.Reserve(K);

	int32 CurK = K;
	int32 CurW = EffectiveW;
	for (int32 i = N - 1; i >= 0 && CurK > 0; --i)
	{
		if (Take[i * StrideK + CurK * StrideW + CurW] == 1)
		{
			SelectedItems.Add(ValidItems[i]);
			CurW -= FMath::Max(1, ValidItems[i]->GetItemWeight());
			CurK -= 1;
		}
	}

	// Restore original relative ordering
	for (int32 Left = 0, Right = SelectedItems.Num() - 1; Left < Right; ++Left, --Right)
	{
		SelectedItems.Swap(Left, Right);
	}

	return SelectedItems;
}
/*------------------------------------------------------------------*/

bool ULootInventory::RemoveLootItemAt(int32 Index)
{
	if (!LootItems.IsValidIndex(Index))
	{
		return false;
	}

	LootItems.RemoveAt(Index);
	OnLootInventoryChanged.Broadcast();
	return true;
}

int32 ULootInventory::GetCurrentTotalWeight() const
{
	int32 Total = 0;
	for (const ULootItem* Item : LootItems)
	{
		if (Item != nullptr)
		{
			Total += Item->GetItemWeight();
		}
	}
	return Total;
}

int32 ULootInventory::GetCurrentTotalValue() const
{
	int32 Total = 0;
	for (const ULootItem* Item : LootItems)
	{
		if (Item != nullptr)
		{
			Total += Item->GetItemValue();
		}
	}
	return Total;
}

/*------------------------------------------------------------------*/
// 1. Weight Ascending -> Quick Sort
void ULootInventory::SortByWeightAscending_QuickSort()
{
	if (LootItems.Num() <= 1) return;

	QuickSortWeightAsc(LootItems, 0, LootItems.Num() - 1);
	OnLootInventoryChanged.Broadcast();
}

void ULootInventory::QuickSortWeightAsc(TArray<ULootItem*>& Arr, int32 Low, int32 High)
{
	if (Low < High)
	{
		const int32 PivotIdx = PartitionWeightAsc(Arr, Low, High);
		QuickSortWeightAsc(Arr, Low, PivotIdx - 1);
		QuickSortWeightAsc(Arr, PivotIdx + 1, High);
	}
}

int32 ULootInventory::PartitionWeightAsc(TArray<ULootItem*>& Arr, int32 Low, int32 High)
{
	const int32 PivotWeight = Arr[High] ? Arr[High]->GetItemWeight() : 0;
	int32 i = Low - 1;

	for (int32 j = Low; j < High; ++j)
	{
		const int32 CurrWeight = Arr[j] ? Arr[j]->GetItemWeight() : 0;
		if (CurrWeight <= PivotWeight)
		{
			++i;
			Arr.Swap(i, j);
		}
	}

	Arr.Swap(i + 1, High);
	return i + 1;
}

/*------------------------------------------------------------------*/
// 2. Weight Descending -> Merge Sort
void ULootInventory::SortByWeightDescending_MergeSort()
{
	if (LootItems.Num() <= 1) return;

	MergeSortWeightDesc(LootItems, 0, LootItems.Num() - 1);
	OnLootInventoryChanged.Broadcast();
}

void ULootInventory::MergeSortWeightDesc(TArray<ULootItem*>& Arr, int32 Left, int32 Right)
{
	if (Left >= Right) return;

	const int32 Mid = Left + (Right - Left) / 2;
	MergeSortWeightDesc(Arr, Left, Mid);
	MergeSortWeightDesc(Arr, Mid + 1, Right);
	MergeWeightDesc(Arr, Left, Mid, Right);
}

void ULootInventory::MergeWeightDesc(TArray<ULootItem*>& Arr, int32 Left, int32 Mid, int32 Right)
{
	const int32 LeftSize = Mid - Left + 1;
	const int32 RightSize = Right - Mid;

	TArray<ULootItem*> LeftArr;
	TArray<ULootItem*> RightArr;
	LeftArr.Reserve(LeftSize);
	RightArr.Reserve(RightSize);

	for (int32 i = 0; i < LeftSize; ++i)
	{
		LeftArr.Add(Arr[Left + i]);
	}
	for (int32 j = 0; j < RightSize; ++j)
	{
		RightArr.Add(Arr[Mid + 1 + j]);
	}

	int32 i = 0, j = 0, k = Left;
	while (i < LeftSize && j < RightSize)
	{
		const int32 LeftW = LeftArr[i] ? LeftArr[i]->GetItemWeight() : 0;
		const int32 RightW = RightArr[j] ? RightArr[j]->GetItemWeight() : 0;

		// Descending order: place the heavier item first
		if (LeftW >= RightW)
		{
			Arr[k++] = LeftArr[i++];
		}
		else
		{
			Arr[k++] = RightArr[j++];
		}
	}

	while (i < LeftSize)
	{
		Arr[k++] = LeftArr[i++];
	}
	while (j < RightSize)
	{
		Arr[k++] = RightArr[j++];
	}
}

/*------------------------------------------------------------------*/
// 3. Value Ascending -> LSD Radix Sort
void ULootInventory::SortByValueAscending_RadixSort()
{
	if (LootItems.Num() <= 1) return;

	int32 MaxVal = 0;
	for (const ULootItem* Item : LootItems)
	{
		if (Item != nullptr && Item->GetItemValue() > MaxVal)
		{
			MaxVal = Item->GetItemValue();
		}
	}

	for (int32 Exp = 1; MaxVal / Exp > 0; Exp *= 10)
	{
		CountingSortByDigit(LootItems, Exp);
	}

	OnLootInventoryChanged.Broadcast();
}

void ULootInventory::CountingSortByDigit(TArray<ULootItem*>& Arr, int32 Exp)
{
	const int32 N = Arr.Num();
	TArray<ULootItem*> Output;
	Output.SetNumZeroed(N);

	int32 Count[10] = { 0 };

	for (int32 i = 0; i < N; ++i)
	{
		const int32 Val = Arr[i] ? FMath::Max(0, Arr[i]->GetItemValue()) : 0;
		const int32 Digit = (Val / Exp) % 10;
		Count[Digit]++;
	}

	// Prefix sums for stable placement
	for (int32 d = 1; d < 10; ++d)
	{
		Count[d] += Count[d - 1];
	}

	// Build output right-to-left to preserve stability
	for (int32 i = N - 1; i >= 0; --i)
	{
		const int32 Val = Arr[i] ? FMath::Max(0, Arr[i]->GetItemValue()) : 0;
		const int32 Digit = (Val / Exp) % 10;
		Output[Count[Digit] - 1] = Arr[i];
		Count[Digit]--;
	}

	for (int32 i = 0; i < N; ++i)
	{
		Arr[i] = Output[i];
	}
}

/*------------------------------------------------------------------*/
// 4. Value Descending -> Insertion Sort
void ULootInventory::SortByValueDescending_InsertionSort()
{
	const int32 N = LootItems.Num();
	if (N <= 1) return;

	for (int32 i = 1; i < N; ++i)
	{
		ULootItem* KeyItem = LootItems[i];
		const int32 KeyValue = KeyItem ? KeyItem->GetItemValue() : 0;
		int32 j = i - 1;

		// Descending order: shift smaller values to the right
		while (j >= 0 && (LootItems[j] ? LootItems[j]->GetItemValue() : 0) < KeyValue)
		{
			LootItems[j + 1] = LootItems[j];
			--j;
		}
		LootItems[j + 1] = KeyItem;
	}

	OnLootInventoryChanged.Broadcast();
}

/*------------------------------------------------------------------*/
// 5. 0/1 Knapsack 2-Approximation Algorithm
// Compares (A) Greedy selection by Value/Weight ratio vs (B) Best single item that fits
FLootRecommendationResult ULootInventory::GetRecommendedCombination(const TArray<ULootItem*>& CandidateItems, int32 TargetWeightLimit) const
{
	FLootRecommendationResult Result;
	const int32 Capacity = (TargetWeightLimit > 0) ? TargetWeightLimit : MaxWeightLimit;

	// Filter valid items that fit within Capacity
	TArray<ULootItem*> ValidCandidates;
	for (ULootItem* Item : CandidateItems)
	{
		if (Item != nullptr && Item->GetItemWeight() <= Capacity)
		{
			ValidCandidates.Add(Item);
		}
	}

	if (ValidCandidates.Num() == 0)
	{
		return Result;
	}

	// Sort candidates by Value-to-Weight ratio descending (Insertion Sort)
	for (int32 i = 1; i < ValidCandidates.Num(); ++i)
	{
		ULootItem* Key = ValidCandidates[i];
		const float KeyRatio = Key->GetValuePerWeight();
		int32 j = i - 1;

		while (j >= 0 && ValidCandidates[j]->GetValuePerWeight() < KeyRatio)
		{
			ValidCandidates[j + 1] = ValidCandidates[j];
			--j;
		}
		ValidCandidates[j + 1] = Key;
	}

	// Strategy A: Greedy pack by highest Value/Weight ratio (respecting MaxSlots and Capacity)
	FLootRecommendationResult GreedyResult;
	for (ULootItem* Item : ValidCandidates)
	{
		if (GreedyResult.RecommendedItems.Num() >= MaxSlots)
		{
			break;
		}
		if (GreedyResult.TotalWeight + Item->GetItemWeight() <= Capacity)
		{
			GreedyResult.RecommendedItems.Add(Item);
			GreedyResult.TotalWeight += Item->GetItemWeight();
			GreedyResult.TotalValue += Item->GetItemValue();
		}
	}

	// Strategy B: Best single item that fits within Capacity (guarantees 2-approximation bound)
	ULootItem* BestSingleItem = nullptr;
	for (ULootItem* Item : ValidCandidates)
	{
		if (BestSingleItem == nullptr || Item->GetItemValue() > BestSingleItem->GetItemValue())
		{
			BestSingleItem = Item;
		}
	}

	if (BestSingleItem != nullptr && BestSingleItem->GetItemValue() > GreedyResult.TotalValue)
	{
		Result.RecommendedItems.Add(BestSingleItem);
		Result.TotalWeight = BestSingleItem->GetItemWeight();
		Result.TotalValue = BestSingleItem->GetItemValue();
		return Result;
	}

	return GreedyResult;
}

FLootRecommendationResult ULootInventory::GetRecommendedFromCurrentInventory(int32 TargetWeightLimit) const
{
	return GetRecommendedCombination(LootItems, TargetWeightLimit);
}