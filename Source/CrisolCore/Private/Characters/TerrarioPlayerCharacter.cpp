// Copyright Epic Games, Inc. All Rights Reserved.

#include "Characters/TerrarioPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

ATerrarioPlayerCharacter::ATerrarioPlayerCharacter()
{
    // Set size for collision capsule
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

    // Don't rotate when the controller rotates
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    // Configure character movement
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
    GetCharacterMovement()->JumpZVelocity = 700.0f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->MaxWalkSpeed = 500.0f;
    GetCharacterMovement()->MinAnalogWalkSpeed = 20.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 2000.0f;

    // Initialize combat stats
    CombatStats = FCombatStats();
    CurrentStance = ECombatStance::Neutral;
    CurrentWeapon = EWeaponType::Unarmed;

    // Initialize state
    bIsAttacking = false;
    bIsBlocking = false;
    LastAttackTime = 0.0f;

    // Enable ticking
    PrimaryActorTick.bCanEverTick = true;
}

void ATerrarioPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Add Input Mapping Context
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            if (DefaultMappingContext)
            {
                Subsystem->AddMappingContext(DefaultMappingContext, 0);
            }
        }
    }

    UE_LOG(LogTemp, Log, TEXT("TerrarioPlayerCharacter: BeginPlay - Health: %f"), CombatStats.Health);
}

void ATerrarioPlayerCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Regenerate stamina
    if (CombatStats.Stamina < CombatStats.MaxStamina)
    {
        CombatStats.Stamina = FMath::Min(
            CombatStats.Stamina + (20.0f * DeltaTime),
            CombatStats.MaxStamina
        );
    }
}

void ATerrarioPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Set up action bindings
    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // Moving
        if (MoveAction)
        {
            EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATerrarioPlayerCharacter::Move);
        }

        // Looking
        if (LookAction)
        {
            EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATerrarioPlayerCharacter::Look);
        }

        // Combat Actions
        if (LightAttackAction)
        {
            EnhancedInputComponent->BindAction(LightAttackAction, ETriggerEvent::Triggered, this, &ATerrarioPlayerCharacter::PerformLightAttack);
        }

        if (HeavyAttackAction)
        {
            EnhancedInputComponent->BindAction(HeavyAttackAction, ETriggerEvent::Triggered, this, &ATerrarioPlayerCharacter::PerformHeavyAttack);
        }
    }
}

void ATerrarioPlayerCharacter::Move(const FInputActionValue& Value)
{
    FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        // Find forward direction
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);

        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        // Add movement
        AddMovementInput(ForwardDirection, MovementVector.Y);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void ATerrarioPlayerCharacter::Look(const FInputActionValue& Value)
{
    FVector2D LookAxisVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        AddControllerYawInput(LookAxisVector.X);
        AddControllerPitchInput(LookAxisVector.Y);
    }
}

void ATerrarioPlayerCharacter::PerformLightAttack()
{
    if (bIsAttacking || CombatStats.Stamina < 10.0f)
    {
        return;
    }

    UE_LOG(LogTemp, Log, TEXT("TerrarioPlayerCharacter: Light Attack"));

    bIsAttacking = true;
    CombatStats.Stamina -= 10.0f;
    LastAttackTime = GetWorld()->GetTimeSeconds();

    // TODO: Play attack animation
    // TODO: Perform hit detection

    // Reset attack state after animation (placeholder)
    FTimerHandle AttackTimerHandle;
    GetWorld()->GetTimerManager().SetTimer(AttackTimerHandle, [this]()
    {
        bIsAttacking = false;
    }, 0.5f, false);
}

void ATerrarioPlayerCharacter::PerformHeavyAttack()
{
    if (bIsAttacking || CombatStats.Stamina < 25.0f)
    {
        return;
    }

    UE_LOG(LogTemp, Log, TEXT("TerrarioPlayerCharacter: Heavy Attack"));

    bIsAttacking = true;
    CombatStats.Stamina -= 25.0f;
    LastAttackTime = GetWorld()->GetTimeSeconds();

    // TODO: Play heavy attack animation
    // TODO: Perform hit detection with higher damage

    // Reset attack state after animation (placeholder)
    FTimerHandle AttackTimerHandle;
    GetWorld()->GetTimerManager().SetTimer(AttackTimerHandle, [this]()
    {
        bIsAttacking = false;
    }, 1.0f, false);
}

void ATerrarioPlayerCharacter::PerformBlock()
{
    if (CombatStats.Stamina < 5.0f)
    {
        return;
    }

    UE_LOG(LogTemp, Log, TEXT("TerrarioPlayerCharacter: Block"));

    bIsBlocking = !bIsBlocking;
    CurrentStance = bIsBlocking ? ECombatStance::Defensive : ECombatStance::Neutral;

    // TODO: Update animation state
}

void ATerrarioPlayerCharacter::PerformDodge()
{
    if (CombatStats.Stamina < 20.0f)
    {
        return;
    }

    UE_LOG(LogTemp, Log, TEXT("TerrarioPlayerCharacter: Dodge"));

    CombatStats.Stamina -= 20.0f;

    // TODO: Perform dodge roll with i-frames
    // TODO: Play dodge animation
}

void ATerrarioPlayerCharacter::TakeDamageCustom(const FDamageInfo& DamageInfo)
{
    if (!IsAlive())
    {
        return;
    }

    float FinalDamage = DamageInfo.Amount;

    // Apply defense reduction
    FinalDamage = FMath::Max(FinalDamage - CombatStats.Defense, 0.0f);

    // Apply blocking reduction
    if (bIsBlocking)
    {
        FinalDamage *= 0.5f; // 50% damage reduction when blocking
    }

    // Apply damage
    CombatStats.Health = FMath::Max(CombatStats.Health - FinalDamage, 0.0f);

    UE_LOG(LogTemp, Warning, TEXT("TerrarioPlayerCharacter: Took %f damage (Health: %f/%f)"),
        FinalDamage, CombatStats.Health, CombatStats.MaxHealth);

    // Check death
    if (!IsAlive())
    {
        UE_LOG(LogTemp, Error, TEXT("TerrarioPlayerCharacter: Died"));
        // TODO: Handle death
    }
}

bool ATerrarioPlayerCharacter::IsAlive() const
{
    return CombatStats.Health > 0.0f;
}
