// Fill out your copyright notice in the Description page of Project Settings.


#include "Loading.h"
#include "Blueprint/UserWidget.h"
#include "ContentStreaming.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "GameFramework/PlayerController.h"
#include "../SoulLikeCharacter.h"

ULoadingComponent::ULoadingComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void ULoadingComponent::BeginPlay()
{
	Super::BeginPlay();

	if (LoadingWidgetClass)
	{
		LoadingWidget = CreateWidget<UUserWidget>(GetWorld(), LoadingWidgetClass);
		if (LoadingWidget)
		{
			LoadingWidget->AddToViewport(100); // HUD 위에 덮기
		}
	}

	if (APawn* Pawn = Cast<APawn>(GetOwner()))
	{
		Pawn->DisableInput(Cast<APlayerController>(Pawn->GetController()));
	}

	PrewarmSkillFX();
	GetWorld()->GetTimerManager().SetTimer(LoadingTimerHandle, this, &ULoadingComponent::FinishLoading, 0.1f, false);
}

void ULoadingComponent::PrewarmSkillFX()
{
	const ASoulLikeCharacter* Player = Cast<ASoulLikeCharacter>(GetOwner());
	if (!Player) return;

	const FVector Loc = Player->GetActorLocation();
	auto Warm = [this, Loc](UNiagaraSystem* System)
		{
			if (!System) return;
			UNiagaraComponent* FX = UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, System, Loc, FRotator::ZeroRotator, FVector(0.01f), false, true, ENCPoolMethod::None, false); // 셰이더 미리 준비
			if (FX) PrewarmFX.Add(FX);
		};

	for (const FSwordSkill& Skill : Player->Skills)
	{
		Warm(Skill.Trail);
		Warm(Skill.CastFX);
	}
}

void ULoadingComponent::FinishLoading()
{
	IStreamingManager::Get().StreamAllResources(5.f);
	GetWorld()->GetTimerManager().SetTimer(LoadingTimerHandle, this, &ULoadingComponent::HideLoading, LoadingHoldTime, false);
}

void ULoadingComponent::HideLoading()
{
	for (UNiagaraComponent* FX : PrewarmFX)
	{
		if (FX) FX->DestroyComponent();
	}
	PrewarmFX.Reset();

	if (LoadingWidget)
	{
		LoadingWidget->RemoveFromParent();
		LoadingWidget = nullptr;
	}

	if (APawn* Pawn = Cast<APawn>(GetOwner()))
	{
		Pawn->EnableInput(Cast<APlayerController>(Pawn->GetController()));
	}
}