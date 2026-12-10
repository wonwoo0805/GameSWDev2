// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BGM.generated.h"

class USoundBase;
class UAudioComponent;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SOULLIKE_API UBGMComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UBGMComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BGM")
	TMap<FName, TObjectPtr<USoundBase>> FieldBGMs; // 필드 BGM

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BGM")
	TMap<FName, TObjectPtr<USoundBase>> BossBGMs; // 보스 BGM

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BGM")
	float BGMVolume = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BGM")
	float BGMFadeTime = 2.f;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<UAudioComponent> BGMComp;

	bool bBossBGM = false;
	FTimerHandle BGMTimerHandle;

	void PlayBGM(USoundBase* Sound);
	void CheckBossBGM();
};