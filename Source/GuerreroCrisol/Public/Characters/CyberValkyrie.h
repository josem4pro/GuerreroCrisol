// CyberValkyrie.h
// Cyber Amazon Character - Tactical Warrior with Cyan Tech
// Project: El Crisol del Guerrero

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "CyberValkyrie.generated.h"

// Forward Declarations
class UInputMappingContext;
class UInputAction;
class USpringArmComponent;
class UCameraComponent;
class UNiagaraSystem;
class UNiagaraComponent;
class UAnimMontage;

/**
 * CYBER AMAZON Character Class
 *
 * Implementa un personaje de combate táctico con:
 * - Sistema de combate cuerpo a cuerpo (ataques ligeros/pesados)
 * - Sistema de defensa (bloqueo, esquiva con i-frames)
 * - Enhanced Input System (UE5)
 * - VFX integration con Niagara
 * - PBR materials con emissive tech glow
 *
 * Para usar en Blueprint: heredar de esta clase (BP_CyberValkyrie)
 */
UCLASS()
class GUERREROCRISOL_API ACyberValkyrie : public ACharacter
{
	GENERATED_BODY()

public:
	// Constructor
	ACyberValkyrie();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Damage handling (override de ACharacter)
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
		class AController* EventInstigator, AActor* DamageCauser) override;

	//=============================================================================
	// COMPONENTS
	//=============================================================================

protected:
	/** Camera boom positioning the camera behind character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	/** Block shield VFX component (spawned dynamically) */
	UPROPERTY()
	UNiagaraComponent* BlockShieldVFX;

	//=============================================================================
	// ENHANCED INPUT - INPUT ACTIONS
	//=============================================================================

protected:
	/** Input Mapping Context */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* InputMappingContext;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LookAction;

	/** Light Attack Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* AttackLightAction;

	/** Heavy Attack Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* AttackHeavyAction;

	/** Dodge Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* DodgeAction;

	/** Block Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* BlockAction;

	//=============================================================================
	// INPUT HANDLERS
	//=============================================================================

protected:
	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	/** Called when light attack is triggered */
	void AttackLight();

	/** Called when heavy attack is triggered */
	void AttackHeavy();

	/** Called when dodge is triggered */
	void Dodge();

	/** Called when block is pressed/released */
	void BlockPressed();
	void BlockReleased();

	//=============================================================================
	// COMBAT STATS
	//=============================================================================

protected:
	/** Maximum Health */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Stats")
	float MaxHealth;

	/** Current Health */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat Stats")
	float CurrentHealth;

	/** Attack Power (base damage) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Stats")
	float AttackPower;

	/** Defense (damage reduction) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Stats")
	float Defense;

	/** Movement Speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Stats")
	float MovementSpeed;

	//=============================================================================
	// COMBAT STATE
	//=============================================================================

protected:
	/** Is currently attacking */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat State")
	bool bIsAttacking;

	/** Is currently blocking */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat State")
	bool bIsBlocking;

	/** Is currently dodging */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat State")
	bool bIsDodging;

	/** Is dead */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat State")
	bool bIsDead;

	//=============================================================================
	// COOLDOWNS
	//=============================================================================

protected:
	/** Light attack cooldown duration */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Cooldowns")
	float LightAttackCooldown;

	/** Heavy attack cooldown duration */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Cooldowns")
	float HeavyAttackCooldown;

	/** Dodge cooldown duration */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Cooldowns")
	float DodgeCooldown;

	/** Timestamp of last light attack */
	float LastLightAttackTime;

	/** Timestamp of last heavy attack */
	float LastHeavyAttackTime;

	/** Timestamp of last dodge */
	float LastDodgeTime;

	//=============================================================================
	// ANIMATIONS
	//=============================================================================

protected:
	/** Light attack animation montage */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimMontage* LightAttackMontage;

	/** Heavy attack animation montage */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimMontage* HeavyAttackMontage;

	/** Dodge animation montage */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimMontage* DodgeMontage;

	/** Hit reaction animation montage */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimMontage* HitReactionMontage;

	/** Death animation montage */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	UAnimMontage* DeathMontage;

	//=============================================================================
	// VFX
	//=============================================================================

protected:
	/** Weapon trail VFX (spawned on attacks) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	UNiagaraSystem* WeaponTrailVFX;

	/** Block shield VFX (spawned on block) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	UNiagaraSystem* BlockShieldVFXAsset;

	/** Dodge trail VFX (spawned on dodge) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	UNiagaraSystem* DodgeTrailVFX;

	//=============================================================================
	// COMBAT FUNCTIONS
	//=============================================================================

protected:
	/**
	 * Execute attack logic
	 * @param bIsHeavy - True if heavy attack, false if light
	 */
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ExecuteAttack(bool bIsHeavy);

	/**
	 * Check if attack is on cooldown
	 * @param bIsHeavy - True to check heavy attack, false for light
	 * @return True if attack is available (off cooldown)
	 */
	bool CanAttack(bool bIsHeavy) const;

	/**
	 * Check if dodge is available
	 * @return True if dodge is off cooldown
	 */
	bool CanDodge() const;

	/**
	 * Apply damage to target actors in attack range
	 * @param Damage - Amount of damage to apply
	 */
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ApplyDamageToTargets(float Damage);

	/**
	 * Trigger death sequence
	 */
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Die();

	/**
	 * Spawn weapon trail VFX
	 */
	UFUNCTION(BlueprintCallable, Category = "VFX")
	void SpawnWeaponTrail();

	/**
	 * Spawn block shield VFX
	 */
	UFUNCTION(BlueprintCallable, Category = "VFX")
	void SpawnBlockShield();

	/**
	 * Destroy block shield VFX
	 */
	UFUNCTION(BlueprintCallable, Category = "VFX")
	void DestroyBlockShield();

	/**
	 * Spawn dodge trail VFX
	 */
	UFUNCTION(BlueprintCallable, Category = "VFX")
	void SpawnDodgeTrail();

	//=============================================================================
	// ANIMATION CALLBACKS
	//=============================================================================

protected:
	/** Called when attack animation completes */
	UFUNCTION()
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	/** Called when dodge animation completes */
	UFUNCTION()
	void OnDodgeMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	//=============================================================================
	// GETTERS
	//=============================================================================

public:
	/** Get current health */
	UFUNCTION(BlueprintPure, Category = "Combat Stats")
	FORCEINLINE float GetCurrentHealth() const { return CurrentHealth; }

	/** Get max health */
	UFUNCTION(BlueprintPure, Category = "Combat Stats")
	FORCEINLINE float GetMaxHealth() const { return MaxHealth; }

	/** Get health percentage (0.0 - 1.0) */
	UFUNCTION(BlueprintPure, Category = "Combat Stats")
	FORCEINLINE float GetHealthPercentage() const
	{
		return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f;
	}

	/** Is character dead */
	UFUNCTION(BlueprintPure, Category = "Combat State")
	FORCEINLINE bool IsDead() const { return bIsDead; }

	/** Is character attacking */
	UFUNCTION(BlueprintPure, Category = "Combat State")
	FORCEINLINE bool IsAttacking() const { return bIsAttacking; }

	/** Is character blocking */
	UFUNCTION(BlueprintPure, Category = "Combat State")
	FORCEINLINE bool IsBlocking() const { return bIsBlocking; }

	/** Is character dodging */
	UFUNCTION(BlueprintPure, Category = "Combat State")
	FORCEINLINE bool IsDodging() const { return bIsDodging; }

	/** Get camera boom component */
	FORCEINLINE USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Get follow camera component */
	FORCEINLINE UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};
