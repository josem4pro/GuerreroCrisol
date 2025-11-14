// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Types/CrisolTypes.h"
#include "TerrarioPlayerCharacter.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

/**
 * ATerrarioPlayerCharacter
 *
 * Main player character for GuerreroCrisol.
 * Supports both player control and RL agent control.
 */
UCLASS(config=Game)
class CRISOLCORE_API ATerrarioPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ATerrarioPlayerCharacter();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    // Combat Stats
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    FCombatStats CombatStats;

    // Combat Stance
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    ECombatStance CurrentStance;

    // Weapon
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    EWeaponType CurrentWeapon;

    // Combat Actions
    UFUNCTION(BlueprintCallable, Category = "Combat")
    void PerformLightAttack();

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void PerformHeavyAttack();

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void PerformBlock();

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void PerformDodge();

    // Damage Handling
    UFUNCTION(BlueprintCallable, Category = "Combat")
    void TakeDamageCustom(const FDamageInfo& DamageInfo);

    UFUNCTION(BlueprintCallable, Category = "Combat")
    bool IsAlive() const;

protected:
    // Input Actions (Enhanced Input System)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputMappingContext* DefaultMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* MoveAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* LookAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* LightAttackAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    UInputAction* HeavyAttackAction;

    // Input Callbacks
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);

private:
    // Internal state
    bool bIsAttacking;
    bool bIsBlocking;
    float LastAttackTime;
};
