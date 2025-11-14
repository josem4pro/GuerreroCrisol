// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "CrisolTypes.generated.h"

/**
 * Enum: Combat Stance
 * Defines the combat posture of a character
 */
UENUM(BlueprintType)
enum class ECombatStance : uint8
{
    Neutral     UMETA(DisplayName = "Neutral"),
    Offensive   UMETA(DisplayName = "Offensive"),
    Defensive   UMETA(DisplayName = "Defensive"),
    Evasive     UMETA(DisplayName = "Evasive")
};

/**
 * Enum: Weapon Type
 * Categorizes weapon archetypes
 */
UENUM(BlueprintType)
enum class EWeaponType : uint8
{
    Unarmed     UMETA(DisplayName = "Unarmed"),
    Sword       UMETA(DisplayName = "Sword"),
    Axe         UMETA(DisplayName = "Axe"),
    Spear       UMETA(DisplayName = "Spear"),
    Bow         UMETA(DisplayName = "Bow"),
    Magic       UMETA(DisplayName = "Magic")
};

/**
 * Enum: Damage Type
 * Categorizes types of damage
 */
UENUM(BlueprintType)
enum class EDamageType : uint8
{
    Physical    UMETA(DisplayName = "Physical"),
    Fire        UMETA(DisplayName = "Fire"),
    Ice         UMETA(DisplayName = "Ice"),
    Lightning   UMETA(DisplayName = "Lightning"),
    Poison      UMETA(DisplayName = "Poison"),
    Holy        UMETA(DisplayName = "Holy"),
    Dark        UMETA(DisplayName = "Dark")
};

/**
 * Struct: Combat Stats
 * Encapsulates core combat statistics
 */
USTRUCT(BlueprintType)
struct FCombatStats
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    float Health = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    float MaxHealth = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    float Stamina = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    float MaxStamina = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    float AttackPower = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    float Defense = 5.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    float MoveSpeed = 600.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    float AttackSpeed = 1.0f;

    FCombatStats()
        : Health(100.0f)
        , MaxHealth(100.0f)
        , Stamina(100.0f)
        , MaxStamina(100.0f)
        , AttackPower(10.0f)
        , Defense(5.0f)
        , MoveSpeed(600.0f)
        , AttackSpeed(1.0f)
    {
    }
};

/**
 * Struct: Damage Info
 * Encapsulates information about damage events
 */
USTRUCT(BlueprintType)
struct FDamageInfo
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
    float Amount = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
    EDamageType DamageType = EDamageType::Physical;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
    AActor* Instigator = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
    FVector HitLocation = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
    FVector HitNormal = FVector::UpVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
    bool bIsCritical = false;

    FDamageInfo()
        : Amount(0.0f)
        , DamageType(EDamageType::Physical)
        , Instigator(nullptr)
        , HitLocation(FVector::ZeroVector)
        , HitNormal(FVector::UpVector)
        , bIsCritical(false)
    {
    }
};

/**
 * Struct: Training Metrics
 * Stores metrics for RL training
 */
USTRUCT(BlueprintType)
struct FTrainingMetrics
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Training")
    int32 EpisodeNumber = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Training")
    float TotalReward = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Training")
    int32 StepCount = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Training")
    float EpisodeDuration = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Training")
    bool bEpisodeComplete = false;

    FTrainingMetrics()
        : EpisodeNumber(0)
        , TotalReward(0.0f)
        , StepCount(0)
        , EpisodeDuration(0.0f)
        , bEpisodeComplete(false)
    {
    }
};
