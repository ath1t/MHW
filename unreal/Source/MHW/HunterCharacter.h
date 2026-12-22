#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HunterCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

// Third-person hunter. Input actions are built in code so the project
// packages for Wasm without editor-authored input assets; swap in
// editor assets later without changing gameplay code.
UCLASS()
class MHW_API AHunterCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AHunterCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunter")
	float MaxHealth = 100.f;
	UPROPERTY(BlueprintReadOnly, Category = "Hunter")
	float Health = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunter")
	float MaxStamina = 100.f;
	UPROPERTY(BlueprintReadOnly, Category = "Hunter")
	float Stamina = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunter")
	float DodgeStaminaCost = 25.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hunter")
	float DodgeIFrameSeconds = 0.35f;

	bool IsDodging() const { return DodgeTimeRemaining > 0.f; }
	void ApplyHunterDamage(float Amount);

protected:
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartDodge();
	void Attack();
	void Special();

private:
	TObjectPtr<UInputMappingContext> MappingContext;
	TObjectPtr<UInputAction> MoveAction;
	TObjectPtr<UInputAction> LookAction;
	TObjectPtr<UInputAction> DodgeAction;
	TObjectPtr<UInputAction> AttackAction;
	TObjectPtr<UInputAction> SpecialAction;
	float DodgeTimeRemaining = 0.f;
};
