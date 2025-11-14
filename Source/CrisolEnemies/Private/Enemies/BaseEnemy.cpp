// Copyright Epic Games, Inc. All Rights Reserved.

#include "Enemies/BaseEnemy.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ABaseEnemy::ABaseEnemy()
{
    // Set default capsule size
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

    // Configure movement
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = 400.0f;

    // Initialize combat stats
    CombatStats = FCombatStats();
    CombatStats.Health = 50.0f;
    CombatStats.MaxHealth = 50.0f;
    CombatStats.AttackPower = 5.0f;

    // Initialize properties
    AggroRange = 1000.0f;
    AttackRange = 150.0f;
    CurrentTarget = nullptr;
    LastAttackTime = 0.0f;

    PrimaryActorTick.bCanEverTick = true;
}

void ABaseEnemy::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemp, Log, TEXT("BaseEnemy: Spawned with Health: %f"), CombatStats.Health);
}

void ABaseEnemy::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // TODO: Implement basic AI behavior
    // - Find target within aggro range
    // - Move towards target
    // - Attack when in range
}

void ABaseEnemy::PerformAttack()
{
    if (!IsAlive() || !CurrentTarget)
    {
        return;
    }

    float CurrentTime = GetWorld()->GetTimeSeconds();
    if (CurrentTime - LastAttackTime < (1.0f / CombatStats.AttackSpeed))
    {
        return;
    }

    UE_LOG(LogTemp, Log, TEXT("BaseEnemy: Attacking target"));

    LastAttackTime = CurrentTime;

    // TODO: Implement attack logic
    // - Play attack animation
    // - Deal damage to target
}

void ABaseEnemy::TakeDamageCustom(const FDamageInfo& DamageInfo)
{
    if (!IsAlive())
    {
        return;
    }

    float FinalDamage = FMath::Max(DamageInfo.Amount - CombatStats.Defense, 0.0f);
    CombatStats.Health = FMath::Max(CombatStats.Health - FinalDamage, 0.0f);

    UE_LOG(LogTemp, Warning, TEXT("BaseEnemy: Took %f damage (Health: %f/%f)"),
        FinalDamage, CombatStats.Health, CombatStats.MaxHealth);

    if (!IsAlive())
    {
        UE_LOG(LogTemp, Error, TEXT("BaseEnemy: Died"));
        // TODO: Handle death
        Destroy();
    }
}

bool ABaseEnemy::IsAlive() const
{
    return CombatStats.Health > 0.0f;
}
