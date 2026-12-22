#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "HuntGameMode.generated.h"

UCLASS()
class MHW_API AHuntGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AHuntGameMode();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunt")
	int32 MaxFaints = 3;
	UPROPERTY(BlueprintReadOnly, Category = "Hunt")
	int32 Faints = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunt")
	float QuestTimeLimitSeconds = 1800.f;
};
