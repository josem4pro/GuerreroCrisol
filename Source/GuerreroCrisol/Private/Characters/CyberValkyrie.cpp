// CyberValkyrie.cpp
// Implementation of Cyber Amazon Character

#include "CyberValkyrie.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimInstance.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

//=============================================================================
// CONSTRUCTOR
//=============================================================================

ACyberValkyrie::ACyberValkyrie()
{
	// Set this character to call Tick() every frame
	PrimaryActorTick.bCanEverTick = true;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 600.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	// Don't rotate when the controller rotates (camera independent)
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Create camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->SocketOffset = FVector(0.0f, 50.0f, 50.0f);
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 10.0f;

	// Create follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Initialize combat stats
	MaxHealth = 100.0f;
	CurrentHealth = MaxHealth;
	AttackPower = 25.0f;
	Defense = 10.0f;
	MovementSpeed = 600.0f;

	// Initialize combat state
	bIsAttacking = false;
	bIsBlocking = false;
	bIsDodging = false;
	bIsDead = false;

	// Initialize cooldowns
	LightAttackCooldown = 0.5f;
	HeavyAttackCooldown = 1.0f;
	DodgeCooldown = 1.0f;
	LastLightAttackTime = -999.0f;
	LastHeavyAttackTime = -999.0f;
	LastDodgeTime = -999.0f;

	// VFX component initialization
	BlockShieldVFX = nullptr;
}

//=============================================================================
// LIFECYCLE FUNCTIONS
//=============================================================================

void ACyberValkyrie::BeginPlay()
{
	Super::BeginPlay();

	// Initialize health
	CurrentHealth = MaxHealth;

	// Setup Enhanced Input
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}

	// Set initial movement speed
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
}

void ACyberValkyrie::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update animation blueprint variables here if needed
	// (Alternatively, use Animation Blueprint's EventGraph)
}

//=============================================================================
// INPUT SETUP
//=============================================================================

void ACyberValkyrie::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Cast to Enhanced Input Component
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Bind Move action
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACyberValkyrie::Move);
		}

		// Bind Look action
		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACyberValkyrie::Look);
		}

		// Bind Attack Light action
		if (AttackLightAction)
		{
			EnhancedInputComponent->BindAction(AttackLightAction, ETriggerEvent::Started, this, &ACyberValkyrie::AttackLight);
		}

		// Bind Attack Heavy action
		if (AttackHeavyAction)
		{
			EnhancedInputComponent->BindAction(AttackHeavyAction, ETriggerEvent::Started, this, &ACyberValkyrie::AttackHeavy);
		}

		// Bind Dodge action
		if (DodgeAction)
		{
			EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, this, &ACyberValkyrie::Dodge);
		}

		// Bind Block action
		if (BlockAction)
		{
			EnhancedInputComponent->BindAction(BlockAction, ETriggerEvent::Triggered, this, &ACyberValkyrie::BlockPressed);
			EnhancedInputComponent->BindAction(BlockAction, ETriggerEvent::Completed, this, &ACyberValkyrie::BlockReleased);
		}
	}
}

//=============================================================================
// INPUT HANDLERS
//=============================================================================

void ACyberValkyrie::Move(const FInputActionValue& Value)
{
	if (bIsDead || bIsAttacking)
		return;

	// Get input value as Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// Find forward and right directions
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// Get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		// Get right vector
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// Add movement
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void ACyberValkyrie::Look(const FInputActionValue& Value)
{
	// Get input value as Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// Add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ACyberValkyrie::AttackLight()
{
	if (bIsDead || bIsAttacking || !CanAttack(false))
		return;

	// Set attacking state
	bIsAttacking = true;
	LastLightAttackTime = GetWorld()->GetTimeSeconds();

	// Play light attack animation
	if (LightAttackMontage)
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
			AnimInstance->Montage_Play(LightAttackMontage, 1.0f);
			AnimInstance->Montage_SetEndDelegate(FOnMontageEnded::CreateUObject(this, &ACyberValkyrie::OnAttackMontageEnded), LightAttackMontage);
		}
	}

	// Execute attack logic
	ExecuteAttack(false);

	// Spawn weapon trail VFX
	SpawnWeaponTrail();
}

void ACyberValkyrie::AttackHeavy()
{
	if (bIsDead || bIsAttacking || !CanAttack(true))
		return;

	// Set attacking state
	bIsAttacking = true;
	LastHeavyAttackTime = GetWorld()->GetTimeSeconds();

	// Play heavy attack animation
	if (HeavyAttackMontage)
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
			AnimInstance->Montage_Play(HeavyAttackMontage, 1.0f);
			AnimInstance->Montage_SetEndDelegate(FOnMontageEnded::CreateUObject(this, &ACyberValkyrie::OnAttackMontageEnded), HeavyAttackMontage);
		}
	}

	// Execute attack logic (heavy = 1.5x damage)
	ExecuteAttack(true);

	// Spawn weapon trail VFX
	SpawnWeaponTrail();
}

void ACyberValkyrie::Dodge()
{
	if (bIsDead || bIsDodging || !CanDodge())
		return;

	// Set dodging state
	bIsDodging = true;
	LastDodgeTime = GetWorld()->GetTimeSeconds();

	// Play dodge animation
	if (DodgeMontage)
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
			AnimInstance->Montage_Play(DodgeMontage, 1.0f);
			AnimInstance->Montage_SetEndDelegate(FOnMontageEnded::CreateUObject(this, &ACyberValkyrie::OnDodgeMontageEnded), DodgeMontage);
		}
	}

	// Spawn dodge trail VFX
	SpawnDodgeTrail();
}

void ACyberValkyrie::BlockPressed()
{
	if (bIsDead)
		return;

	bIsBlocking = true;

	// Spawn block shield VFX
	SpawnBlockShield();
}

void ACyberValkyrie::BlockReleased()
{
	bIsBlocking = false;

	// Destroy block shield VFX
	DestroyBlockShield();
}

//=============================================================================
// COMBAT FUNCTIONS
//=============================================================================

void ACyberValkyrie::ExecuteAttack(bool bIsHeavy)
{
	// Calculate damage
	float Damage = AttackPower;
	if (bIsHeavy)
	{
		Damage *= 1.5f; // Heavy attacks deal 50% more damage
	}

	// Apply damage to targets in range
	ApplyDamageToTargets(Damage);
}

bool ACyberValkyrie::CanAttack(bool bIsHeavy) const
{
	const float CurrentTime = GetWorld()->GetTimeSeconds();

	if (bIsHeavy)
	{
		return (CurrentTime - LastHeavyAttackTime) >= HeavyAttackCooldown;
	}
	else
	{
		return (CurrentTime - LastLightAttackTime) >= LightAttackCooldown;
	}
}

bool ACyberValkyrie::CanDodge() const
{
	const float CurrentTime = GetWorld()->GetTimeSeconds();
	return (CurrentTime - LastDodgeTime) >= DodgeCooldown;
}

void ACyberValkyrie::ApplyDamageToTargets(float Damage)
{
	// Define attack range (sphere collision)
	const float AttackRadius = 150.0f;
	const FVector AttackOrigin = GetActorLocation() + (GetActorForwardVector() * 100.0f);

	// Find overlapping actors
	TArray<FHitResult> HitResults;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->SweepMultiByChannel(
		HitResults,
		AttackOrigin,
		AttackOrigin,
		FQuat::Identity,
		ECC_Pawn,
		FCollisionShape::MakeSphere(AttackRadius),
		QueryParams
	);

	// Debug visualization (remove in production)
#if WITH_EDITOR
	DrawDebugSphere(GetWorld(), AttackOrigin, AttackRadius, 12, FColor::Red, false, 1.0f);
#endif

	if (bHit)
	{
		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();
			if (HitActor && HitActor != this)
			{
				// Apply damage
				UGameplayStatics::ApplyDamage(
					HitActor,
					Damage,
					GetController(),
					this,
					UDamageType::StaticClass()
				);

				UE_LOG(LogTemp, Log, TEXT("CyberValkyrie dealt %.1f damage to %s"), Damage, *HitActor->GetName());
			}
		}
	}
}

float ACyberValkyrie::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	// Already dead, ignore damage
	if (bIsDead)
		return 0.0f;

	// I-frames during dodge
	if (bIsDodging)
		return 0.0f;

	// Calculate damage mitigation
	float FinalDamage = DamageAmount;

	// Blocking reduces damage by 70%
	if (bIsBlocking)
	{
		FinalDamage *= 0.3f;
	}

	// Apply defense
	FinalDamage = FMath::Max(0.0f, FinalDamage - Defense);

	// Reduce health
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - FinalDamage);

	UE_LOG(LogTemp, Log, TEXT("CyberValkyrie took %.1f damage (%.1f HP remaining)"), FinalDamage, CurrentHealth);

	// Check for death
	if (CurrentHealth <= 0.0f)
	{
		Die();
	}
	else
	{
		// Play hit reaction animation
		if (HitReactionMontage && !bIsAttacking)
		{
			UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
			if (AnimInstance)
			{
				AnimInstance->Montage_Play(HitReactionMontage, 1.0f);
			}
		}
	}

	return FinalDamage;
}

void ACyberValkyrie::Die()
{
	if (bIsDead)
		return;

	bIsDead = true;

	UE_LOG(LogTemp, Warning, TEXT("CyberValkyrie has died!"));

	// Play death animation
	if (DeathMontage)
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
			AnimInstance->Montage_Play(DeathMontage, 1.0f);
		}
	}

	// Disable input
	DisableInput(Cast<APlayerController>(GetController()));

	// Disable collision
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Optional: Destroy actor after delay
	FTimerHandle DeathTimerHandle;
	GetWorldTimerManager().SetTimer(DeathTimerHandle, [this]()
	{
		// Destroy or respawn
		Destroy();
	}, 3.0f, false);
}

//=============================================================================
// VFX FUNCTIONS
//=============================================================================

void ACyberValkyrie::SpawnWeaponTrail()
{
	if (!WeaponTrailVFX)
		return;

	// Get weapon socket (assumes "weapon_r" socket exists on skeleton)
	USkeletalMeshComponent* MeshComp = GetMesh();
	if (!MeshComp)
		return;

	FName SocketName = TEXT("weapon_r");

	// Spawn Niagara System attached to socket
	UNiagaraComponent* TrailComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(
		WeaponTrailVFX,
		MeshComp,
		SocketName,
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		EAttachLocation::SnapToTarget,
		true // Auto destroy
	);

	if (TrailComponent)
	{
		UE_LOG(LogTemp, Log, TEXT("Spawned weapon trail VFX"));
	}
}

void ACyberValkyrie::SpawnBlockShield()
{
	if (!BlockShieldVFXAsset || BlockShieldVFX)
		return; // Already spawned

	// Spawn at character root
	BlockShieldVFX = UNiagaraFunctionLibrary::SpawnSystemAttached(
		BlockShieldVFXAsset,
		RootComponent,
		NAME_None,
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		EAttachLocation::SnapToTarget,
		false // Don't auto destroy
	);

	if (BlockShieldVFX)
	{
		UE_LOG(LogTemp, Log, TEXT("Spawned block shield VFX"));
	}
}

void ACyberValkyrie::DestroyBlockShield()
{
	if (BlockShieldVFX)
	{
		BlockShieldVFX->DestroyComponent();
		BlockShieldVFX = nullptr;

		UE_LOG(LogTemp, Log, TEXT("Destroyed block shield VFX"));
	}
}

void ACyberValkyrie::SpawnDodgeTrail()
{
	if (!DodgeTrailVFX)
		return;

	// Spawn at character location
	UNiagaraComponent* TrailComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(
		DodgeTrailVFX,
		RootComponent,
		NAME_None,
		FVector::ZeroVector,
		FRotator::ZeroRotator,
		EAttachLocation::SnapToTarget,
		true // Auto destroy
	);

	if (TrailComponent)
	{
		UE_LOG(LogTemp, Log, TEXT("Spawned dodge trail VFX"));
	}
}

//=============================================================================
// ANIMATION CALLBACKS
//=============================================================================

void ACyberValkyrie::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	bIsAttacking = false;
	UE_LOG(LogTemp, Log, TEXT("Attack montage ended"));
}

void ACyberValkyrie::OnDodgeMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	bIsDodging = false;
	UE_LOG(LogTemp, Log, TEXT("Dodge montage ended"));
}
