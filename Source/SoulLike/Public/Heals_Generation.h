// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UsableItem.h"
#include "Heals_Generation.generated.h"

/**
 * 
 */
UCLASS()
class SOULLIKE_API UHeals_Generation : public UUsableItem
{
	GENERATED_BODY()
	
public:

	virtual void UseItem(ASoulLikeCharacter* thisCharacter) override;

protected:


private:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = "Heals Data")
	int healAmount_HP;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = "Heals Data")
	int32 healSeconds;
	
};
