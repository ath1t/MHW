#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HunterCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;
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
	virtual void NotifyControllerChanged() override;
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
	// Visible stand-in until the hunter GLB is imported (v0.2). Without
	// it the pawn is an invisible capsule and a working Play test looks
	// like nothing spawned.
	UPROPERTY(VisibleAnywhere, Category = "Hunter")
	TObjectPtr<UStaticMeshComponent> PlaceholderMesh;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartDodge();
	void Attack();
	void Special();

private:
	// Idempotent: safe to call from both NotifyControllerChanged and
	// SetupPlayerInputComponent, whose order is not guaranteed.
	void BuildInput();

	// UPROPERTY so the GC keeps code-built input objects alive.
	UPROPERTY(Transient)
	TObjectPtr<UInputMappingContext> MappingContext;
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> LookAction;
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> DodgeAction;
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> AttackAction;
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> SpecialAction;
	float DodgeTimeRemaining = 0.f;
};
