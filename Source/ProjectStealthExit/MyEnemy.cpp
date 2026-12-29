

#include "MyEnemy.h"
#include "CharacterStateComponent.h"
#include "MyPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "HealthComponent.h"

AMyEnemy::AMyEnemy()
{
 	
	PrimaryActorTick.bCanEverTick = true;
	CharacterStateComponent = CreateDefaultSubobject<UCharacterStateComponent>(TEXT("적 상태"));
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}


void AMyEnemy::BeginPlay()
{
	Super::BeginPlay();
	Player = Cast<AMyPlayer>(UGameplayStatics::GetPlayerPawn(this, 0));
}

void AMyEnemy::MarkDead()
{
	if (!IsValid(CharacterStateComponent) ||
		!CharacterStateComponent->IsAlive())
	{
		return;
	}

	CharacterStateComponent->MarkDead();

	EnableRagdoll();
}

void AMyEnemy::EnableRagdoll()
{
	GetCharacterMovement()->DisableMovement();

	GetCapsuleComponent()->SetCollisionEnabled(
		ECollisionEnabled::NoCollision);

	GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));

	GetMesh()->SetSimulatePhysics(true);
}

bool AMyEnemy::CanSeePlayer() const
{
	if (!IsValid(Player))
	{
		return false;
	}

	bool bAngleValid = false;

	return !Player->CheckAssassinationAngle(this, bAngleValid) && bAngleValid;
}

void AMyEnemy::UpdateEnemyState(float DeltaTime)
{
	if (!IsValid(Player))
	{
		ContinuousDetectionTime = 0.0f;
		return;
	}

	UCharacterStateComponent* EnemyState = CharacterStateComponent.Get();
	UCharacterStateComponent* PlayerCharacterState = IsValid(Player) 
		? Player->GetCharacterStateComponent() : nullptr;
	
	if (!IsValid(EnemyState) || !IsValid(PlayerCharacterState)
		|| !EnemyState->IsAlive()
		|| !PlayerCharacterState->IsAlive())
	{
		ContinuousDetectionTime = 0.0f;
		return;
	}

	if (CanSeePlayer())
	{
		if (ContinuousDetectionTime < 0.0f)
		{
			ContinuousDetectionTime = 0.0f;
		}
		ContinuousDetectionTime = FMath::Min(ContinuousDetectionTime + DeltaTime, 3.0f);

		if (EnemyState->GetAlertState() == EAlertState::Unaware)
		{
			EnemyState->SetAlertState(EAlertState::Suspicious);
			UE_LOG(LogTemp, Log, TEXT("%s: Unaware -> Suspicious"), *GetName());
		}

		if (ContinuousDetectionTime >= 3.0f && EnemyState->GetAlertState() == EAlertState::Suspicious)
		{
			EnemyState->SetAlertState(EAlertState::Alerted);
			UE_LOG(LogTemp, Log, TEXT("%s: Suspicious -> Alerted"), *GetName());
		}
	}

	else
	{
		if (ContinuousDetectionTime > 0.0f)
		{
			ContinuousDetectionTime = 0.0f;
		}
		ContinuousDetectionTime = FMath::Max(ContinuousDetectionTime - DeltaTime, -10.0f);

		if (ContinuousDetectionTime <= -10.0f
			&& EnemyState->GetAlertState() != EAlertState::Unaware)
		{
			EnemyState->SetAlertState(EAlertState::Unaware);
			UE_LOG(LogTemp, Log, TEXT("%s: -> Unaware"), *GetName());
		}
		else if (ContinuousDetectionTime <= -5.0f
			&& EnemyState->IsAlerted())
		{
			EnemyState->SetAlertState(EAlertState::Suspicious);
			UE_LOG(LogTemp, Log, TEXT("%s: Alerted -> Suspicious"), *GetName());
		}
	}
	Player->UpdatePlayerState(EnemyState->GetAlertState());
}

void AMyEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateEnemyState(DeltaTime);
}

void AMyEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


