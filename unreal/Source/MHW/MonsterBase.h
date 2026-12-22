#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MonsterBase.generated.h"

UENUM(BlueprintType)
enum class EMonsterState : uint8
{
	Idle, Combat, Enraged, Fleeing, Sleeping, Captured, Dead
};

// Base for Shadebloom monsters. Rules ported from the Three.js logic:
// part breaks at thresholds, enrage phase, flee-to-nest and sleep,
// capture pays better than carve.
UCLASS()
class MHW_API AMonsterBase : public ACharacter
{
	GENERATED_BODY()

public:
	AMonsterBase();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster")
	FString MonsterName = TEXT("Tuskbane");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster")
	float MaxHealth = 1200.f;
	UPROPERTY(BlueprintReadOnly, Category = "Monster")
	float Health = 1200.f;
	UPROPERTY(BlueprintReadOnly, Category = "Monster")
	EMonsterState State = EMonsterState::Idle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster")
	float EnrageHealthFraction = 0.45f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Monster")
	float FleeHealthFraction = 0.18f;

	// Returns true if this hit broke the named part.
	bool ApplyMonsterDamage(float Amount, FName Part);
	bool TryCapture(int32 DrowsyVials, bool bSnared);

protected:
	TMap<FName, float> PartDamage;
	TSet<FName> BrokenParts;
	UPROPERTY(EditAnywhere, Category = "Monster")
	float PartBreakThreshold = 180.f;
};
