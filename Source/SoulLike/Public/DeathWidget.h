// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DeathWidget.generated.h"

class UButton;

/**
 * Player death screen widget.
 * Clears all active viewport UI, pauses gameplay with UI-only input,
 * and provides Respawn, Return to Main Menu, and Quit buttons.
 */
UCLASS()
class SOULLIKE_API UDeathWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// Removes all currently open widgets, displays only this death UI, and switches to UI-only input
	UFUNCTION(BlueprintCallable, Category = "UI|Death")
	void ShowDeathScreen();

	// Name of the Main Menu level asset
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI|Death")
	FName MainMenuLevelName = FName("MainMenu");

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	UButton* RespawnButton;

	UPROPERTY(meta = (BindWidget))
	UButton* MainMenuButton;

	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton;

	UFUNCTION()
	void OnRespawnClicked();

	UFUNCTION()
	void OnMainMenuClicked();

	UFUNCTION()
	void OnQuitClicked();
};