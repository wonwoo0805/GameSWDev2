// Fill out your copyright notice in the Description page of Project Settings.

#include "DeathWidget.h"
#include "Components/Button.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameFramework/PlayerController.h"

void UDeathWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (RespawnButton)
	{
		RespawnButton->OnClicked.RemoveDynamic(this, &UDeathWidget::OnRespawnClicked);
		RespawnButton->OnClicked.AddDynamic(this, &UDeathWidget::OnRespawnClicked);
	}

	if (MainMenuButton)
	{
		MainMenuButton->OnClicked.RemoveDynamic(this, &UDeathWidget::OnMainMenuClicked);
		MainMenuButton->OnClicked.AddDynamic(this, &UDeathWidget::OnMainMenuClicked);
	}

	if (QuitButton)
	{
		QuitButton->OnClicked.RemoveDynamic(this, &UDeathWidget::OnQuitClicked);
		QuitButton->OnClicked.AddDynamic(this, &UDeathWidget::OnQuitClicked);
	}
}

void UDeathWidget::ShowDeathScreen()
{
	if (IsInViewport())
	{
		return;
	}

	// 1. Close every currently open widget (PlayerHUD, BossHUD, ESC, LootInventory, etc.)
	UWidgetLayoutLibrary::RemoveAllWidgets(GetWorld());

	// 2. Display only this death widget on top
	AddToViewport(100);

	// 3. Pause gameplay so monsters stop attacking
	UGameplayStatics::SetGamePaused(GetWorld(), true);

	// 4. Show cursor and lock input to UI only (blocks ESC, inventory, movement, attack)
	APlayerController* PC = GetOwningPlayer();
	if (!PC)
	{
		PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	}

	if (PC)
	{
		PC->bShowMouseCursor = true;
		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(TakeWidget());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
	}
}

void UDeathWidget::OnRespawnClicked()
{
	APlayerController* PC = GetOwningPlayer();
	if (!PC)
	{
		PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	}

	// Restore game input and hide cursor before reloading the current combat level
	if (PC)
	{
		PC->bShowMouseCursor = false;
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
	}

	UGameplayStatics::SetGamePaused(GetWorld(), false);

	const FString CurrentLevelStr = UGameplayStatics::GetCurrentLevelName(GetWorld(), true);
	UGameplayStatics::OpenLevel(GetWorld(), FName(*CurrentLevelStr));
}

void UDeathWidget::OnMainMenuClicked()
{
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	UGameplayStatics::OpenLevel(GetWorld(), MainMenuLevelName);
}

void UDeathWidget::OnQuitClicked()
{
	APlayerController* PC = GetOwningPlayer();
	if (!PC)
	{
		PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	}

	UKismetSystemLibrary::QuitGame(GetWorld(), PC, EQuitPreference::Quit, false);
}