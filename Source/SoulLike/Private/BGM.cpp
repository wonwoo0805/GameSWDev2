// Fill out your copyright notice in the Description page of Project Settings.


#include "BGM.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "BossHUDWidget.h"
#include "../SoulLikeCharacter.h"

UBGMComponent::UBGMComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// 보스 HUD 있을때 브금 바뀜
void UBGMComponent::BeginPlay()
{
	Super::BeginPlay();

	if (TObjectPtr<USoundBase>* Field = FieldBGMs.Find(FName(*UGameplayStatics::GetCurrentLevelName(this, true))))
	{
		PlayBGM(*Field); // 맵 들어오면 필드곡
	}
	GetWorld()->GetTimerManager().SetTimer(BGMTimerHandle, this, &UBGMComponent::CheckBossBGM, 0.5f, true); // 0.5초마다 보스 HUD 확인
}

void UBGMComponent::PlayBGM(USoundBase* Sound)
{
	if (BGMComp)
	{
		BGMComp->FadeOut(BGMFadeTime, 0.f);
		BGMComp = nullptr;
	}
	if (!Sound) return;

	BGMComp = UGameplayStatics::CreateSound2D(this, Sound, BGMVolume);
	if (BGMComp)
	{
		BGMComp->FadeIn(BGMFadeTime);
	}
}

void UBGMComponent::CheckBossBGM()
{
	const ASoulLikeCharacter* Player = Cast<ASoulLikeCharacter>(GetOwner());
	if (Player && Player->bIsDead) return;

	TArray<UUserWidget*> BossHUDs;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(this, BossHUDs, UBossHUDWidget::StaticClass(), true);
	const bool bBossNow = BossHUDs.Num() > 0;
	if (bBossNow == bBossBGM) return;

	bBossBGM = bBossNow;
	const FName LevelName(*UGameplayStatics::GetCurrentLevelName(this, true));
	const TObjectPtr<USoundBase>* Sound = bBossBGM ? BossBGMs.Find(LevelName) : FieldBGMs.Find(LevelName);
	if (Sound && *Sound)
	{
		PlayBGM(*Sound);
	}
}