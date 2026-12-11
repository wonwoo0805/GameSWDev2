// Fill out your copyright notice in the Description page of Project Settings.


#include "Heals.h"
#include "../SoulLikeCharacter.h"

void UHeals::UseItem(ASoulLikeCharacter* thisCharacter) {
	Add_ConsumeItem(-1);

	if (thisCharacter != nullptr)
	{
		thisCharacter->HealHP(healAmount_HP);
	}

	Super::UseItem(thisCharacter);

	return;
}