#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ShadebloomSaveGame.generated.h"

// Mirrors the Three.js `mhw-save-v2` fields so a one-time import can map
// cleared scrolls, materials, and gear tiers without losing progress.
UCLASS()
class MHW_API UShadebloomSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	TArray<FString> ClearedScrolls;
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	TMap<FString, int32> Materials;
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	int32 WeaponTier = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	int32 ArmorTier = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	int32 Shards = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	int32 Captures = 0;
	UPROPERTY(BlueprintReadWrite, Category = "Save")
	int32 PartBreaks = 0;
};
