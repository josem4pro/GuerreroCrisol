// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Types/CrisolTypes.h"
#include "BaseEnemy.generated.h"

/**
 * ABaseEnemy
 *
 * Base class for all enemy characters in GuerreroCrisol.
 * Provides common combat functionality and AI integration.
 */
UCLASS()
class CRISOLENEMIES_API ABaseEnemy : public ACharacter
{
    GENERATED_BODY()

public:
    ABaseEnemy();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // Combat Stats
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    FCombatStats CombatStats;

    // Enemy Properties
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float AggroRange;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
    float AttackRange;

    // Combat Actions
    UFUNCTION(BlueprintCallable, Category = "Combat")
    void PerformAttack();

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void TakeDamageCustom(const FDamageInfo& DamageInfo);

    UFUNCTION(BlueprintCallable, Category = "Combat")
    bool IsAlive() const;

protected:
    AActor* CurrentTarget;
    float LastAttackTime;
};
