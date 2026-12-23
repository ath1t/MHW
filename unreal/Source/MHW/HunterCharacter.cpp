#include "HunterCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AHunterCharacter::AHunterCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 520.f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 420.f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Placeholder body (see header): engine cube scaled to roughly the
	// capsule (r=42, half-height=96), no collision of its own. Deleted
	// when the hunter GLB lands in v0.2.
	PlaceholderMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderMesh"));
	PlaceholderMesh->SetupAttachment(RootComponent);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
		TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		PlaceholderMesh->SetStaticMesh(CubeMesh.Object);
	}
	PlaceholderMesh->SetRelativeScale3D(FVector(0.7f, 0.7f, 1.8f));
	PlaceholderMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AHunterCharacter::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	Stamina = MaxStamina;
	// NOTE: do not register input here. BeginPlay can run before the
	// pawn is possessed, so GetController() may still be null and the
	// mapping context would silently never be added (dead keys).
}

void AHunterCharacter::BuildInput()
{
	if (MappingContext) { return; } // already built

	// Build input in code (see header note).
	MoveAction = NewObject<UInputAction>(this);
	MoveAction->ValueType = EInputActionValueType::Axis2D;
	LookAction = NewObject<UInputAction>(this);
	LookAction->ValueType = EInputActionValueType::Axis2D;
	DodgeAction = NewObject<UInputAction>(this);
	AttackAction = NewObject<UInputAction>(this);
	SpecialAction = NewObject<UInputAction>(this);

	MappingContext = NewObject<UInputMappingContext>(this);
	auto MapAxis = [this](UInputAction* Action, FKey Key, bool bNegate, bool bSwizzle)
	{
		FEnhancedActionKeyMapping& M = MappingContext->MapKey(Action, Key);
		if (bNegate)
		{
			UInputModifierNegate* Neg = NewObject<UInputModifierNegate>(this);
			M.Modifiers.Add(Neg);
		}
		if (bSwizzle)
		{
			UInputModifierSwizzleAxis* Swz = NewObject<UInputModifierSwizzleAxis>(this);
			Swz->Order = EInputAxisSwizzle::YXZ;
			M.Modifiers.Add(Swz);
		}
	};
	MapAxis(MoveAction, EKeys::W, false, true);
	MapAxis(MoveAction, EKeys::S, true, true);
	MapAxis(MoveAction, EKeys::D, false, false);
	MapAxis(MoveAction, EKeys::A, true, false);
	MappingContext->MapKey(LookAction, EKeys::Mouse2D);
	MappingContext->MapKey(DodgeAction, EKeys::SpaceBar);
	MappingContext->MapKey(AttackAction, EKeys::J);
	MappingContext->MapKey(AttackAction, EKeys::LeftMouseButton);
	MappingContext->MapKey(SpecialAction, EKeys::K);
}

void AHunterCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();
	BuildInput();
	// Runs on possession, when the controller is guaranteed to exist.
	if (APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Sub =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Sub->AddMappingContext(MappingContext, 0);
		}
	}
}

void AHunterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	BuildInput(); // actions must exist before binding, whatever the order
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AHunterCharacter::Move);
		EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &AHunterCharacter::Look);
		EIC->BindAction(DodgeAction, ETriggerEvent::Started, this, &AHunterCharacter::StartDodge);
		EIC->BindAction(AttackAction, ETriggerEvent::Started, this, &AHunterCharacter::Attack);
		EIC->BindAction(SpecialAction, ETriggerEvent::Started, this, &AHunterCharacter::Special);
	}
}

void AHunterCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	DodgeTimeRemaining = FMath::Max(0.f, DodgeTimeRemaining - DeltaSeconds);
	Stamina = FMath::Min(MaxStamina, Stamina + 18.f * DeltaSeconds);
}

void AHunterCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (!Controller || Axis.IsNearlyZero()) { return; }
	const FRotator Yaw(0.f, Controller->GetControlRotation().Yaw, 0.f);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), Axis.Y);
	AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), Axis.X);
}

void AHunterCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(-Axis.Y);
}

void AHunterCharacter::StartDodge()
{
	if (IsDodging() || Stamina < DodgeStaminaCost) { return; }
	Stamina -= DodgeStaminaCost;
	DodgeTimeRemaining = DodgeIFrameSeconds;
	const FVector Dir = GetVelocity().IsNearlyZero()
		? GetActorForwardVector() : GetVelocity().GetSafeNormal();
	LaunchCharacter(Dir * 750.f + FVector(0.f, 0.f, 120.f), true, false);
}

void AHunterCharacter::Attack()
{
	// v0.2: weapon combo + hit trace. Stub keeps input path proven.
	UE_LOG(LogTemp, Log, TEXT("Hunter attack"));
}

void AHunterCharacter::Special()
{
	UE_LOG(LogTemp, Log, TEXT("Hunter special"));
}

void AHunterCharacter::ApplyHunterDamage(float Amount)
{
	if (IsDodging()) { return; } // i-frames
	Health = FMath::Max(0.f, Health - Amount);
}
