#pragma once

#include "CoreMinimal.h"
#include "Skill.generated.h"

class UNiagaraSystem;
class UAnimMontage;

UENUM(BlueprintType)
enum class EElement : uint8
{
	None,
	Fire,
	Ice,
	Lightning,
	Holy,
	Dark
};

UENUM(BlueprintType)
enum class ESkillType : uint8
{
	Enchant,
	Attack
};

USTRUCT(BlueprintType)
struct FSwordSkill
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	FText Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	ESkillType Type = ESkillType::Enchant;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float ManaCost = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	EElement Element = EElement::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	TObjectPtr<UNiagaraSystem> Trail = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float AttackScale = 1.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	TObjectPtr<UAnimMontage> Montage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	TObjectPtr<UNiagaraSystem> CastFX = nullptr;
};