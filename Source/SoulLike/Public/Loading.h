// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Loading.generated.h"

class UUserWidget;
class UNiagaraComponent;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SOULLIKE_API ULoadingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULoadingComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loading")
	TSubclassOf<UUserWidget> LoadingWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loading")
	float LoadingHoldTime = 1.f;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<UUserWidget> LoadingWidget;

	UPROPERTY()
	TArray<TObjectPtr<UNiagaraComponent>> PrewarmFX;

	FTimerHandle LoadingTimerHandle;

	void PrewarmSkillFX();
	void FinishLoading();
	void HideLoading();
};