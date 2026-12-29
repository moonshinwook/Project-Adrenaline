
#include "MyPlayer.h"
#include "MyEnemy.h"
#include "Engine/EngineTypes.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Components/CapsuleComponent.h"
#include "CombatComponent.h"
#include "HealthComponent.h"

AMyPlayer::AMyPlayer()
{
	PrimaryActorTick.bCanEverTick = true;
	CharacterStateComponent = CreateDefaultSubobject<UCharacterStateComponent>(TEXT("플레이어 상태"));
	CombatComponent = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
	HealthComponent =CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
}

void AMyPlayer::BeginPlay()
{
	Super::BeginPlay();
	Enemy = Cast<AMyEnemy>(UGameplayStatics::GetActorOfClass(GetWorld(), AMyEnemy::StaticClass()));
}


void AMyPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}


void AMyPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

bool AMyPlayer::GetAttackWarpTransform(FVector& OutLocation, FRotator& OutRotation)
{
	OutLocation = GetActorLocation();
	OutRotation = GetActorRotation();

	if (!IsValid(Enemy) ||
		!IsValid(Enemy->CharacterStateComponent) ||
		!Enemy->CharacterStateComponent->IsAlive())
	{
		return false;
	}

	const FVector PlayerLocation = GetActorLocation();
	const FVector EnemyLocation = Enemy->GetActorLocation();

	FVector Direction = EnemyLocation - PlayerLocation;
	Direction.Z = 0.0f;

	if (!Direction.Normalize())
	{
		return false;
	}
	const int32 Index = CombatComponent->GetCurrentAttackIndex() - 1;

	if (!AttackWarpOffsets.IsValidIndex(Index))
	{
		return false;
	}

	OutLocation = EnemyLocation
		- Direction * AttackWarpOffsets[Index].X;
	OutLocation.Z = PlayerLocation.Z;

	OutRotation = Direction.Rotation();

	return true;
}



bool AMyPlayer::BeginAssassination()
{
	if (!IsValid(Enemy) || !IsValid(Enemy->CharacterStateComponent) || !Enemy->CharacterStateComponent->IsAlive())
	{
		return false;
	}

	if (bIsAssassinating || CharacterStateComponent->CurrentActionState != EActionState::None)
	{
		UE_LOG(LogTemp, Warning, TEXT("암살 중 상태라 차단"));
		return false; 
	}

	if (!CheckDistanceToEnemy())
	{
		UE_LOG(LogTemp, Warning, TEXT("대상 무효 또는 거리 초과"));
		return false;
	}

	if (!CheckAssassinationAngle())
	{
		UE_LOG(LogTemp, Warning, TEXT("암살 각도 조건 불충족"));
		return false;
	}

	if (!CheckAssassinationPath())
	{
		UE_LOG(LogTemp, Warning, TEXT("장애물이 있습니다."));
		return false;
	}

	if (!CharacterStateComponent->IsAlive() || CharacterStateComponent->IsDetected())
	{
		UE_LOG(LogTemp, Warning, TEXT("플레이어 상태가 사망 또는 발각 상태라 암살 불가"));
		return false;
	}

	UE_LOG(LogTemp, Warning, TEXT("암살 시작 통과"));
	bIsAssassinating = true;
	CharacterStateComponent->CurrentActionState = EActionState::Assassinating;
	SetAssassinationCollisionIgnored(true);
	bUseControllerRotationYaw = false;

	return true;
}

bool AMyPlayer::SetAssassinationCollisionIgnored(bool Ignore)
{
	if (!IsValid(Enemy))
	{
		return false;
	}

	UCapsuleComponent* PlayerCapsule = GetCapsuleComponent();
	UCapsuleComponent* EnemyCapsule = Enemy->GetCapsuleComponent();

	if (!IsValid(PlayerCapsule) || !IsValid(EnemyCapsule))
	{
		return false;
	}

	PlayerCapsule->IgnoreActorWhenMoving(Enemy, Ignore);
	EnemyCapsule->IgnoreActorWhenMoving(this, Ignore);

	return true;
}

void AMyPlayer::EndAssassination()
{
	bIsAssassinating = false;
	if (CharacterStateComponent->CurrentActionState == EActionState::Assassinating)
	{
		CharacterStateComponent->CurrentActionState = EActionState::None;
	}
	SetAssassinationCollisionIgnored(false);
	bUseControllerRotationYaw = true;
}

bool AMyPlayer::CanProcessActionInput()
{
	return IsValid(CharacterStateComponent)
		&& CharacterStateComponent->CanStartAction();
}

bool AMyPlayer::CheckDistanceToEnemy()
{

	if (!IsValid(Enemy))
	{
		UE_LOG(LogTemp, Warning, TEXT("Enemy가 유효하지 않습니다."));
		return false;
	}

	float DistanceToEnemy = FVector::Distance(GetActorLocation(), Enemy->GetActorLocation());

	UE_LOG(LogTemp, Warning, TEXT("Enemy: %s / Distance: %.1f / Range: %.1f"),
		*GetNameSafe(Enemy), DistanceToEnemy, AssassinationRange);

	return DistanceToEnemy <= AssassinationRange;

}

bool AMyPlayer::CheckAssassinationAngle()
{
	bool bAngleValid = false;
	return CheckAssassinationAngle(Enemy, bAngleValid);
}

bool AMyPlayer::CheckAssassinationAngle(const AMyEnemy* TargetEnemy, bool& bOutAngleValid) const
{
	bOutAngleValid = false;
	if (!IsValid(TargetEnemy))
	{
		return false;
	}

	FVector DirectionToPlayer = GetActorLocation() - TargetEnemy->GetActorLocation();
	DirectionToPlayer.Z = 0.0f;

	FVector EnemyForward = TargetEnemy->GetActorForwardVector();
	EnemyForward.Z = 0.0f;

	if (!DirectionToPlayer.Normalize() || !EnemyForward.Normalize())
	{
		return false;
	}

	float Dot = FVector::DotProduct(EnemyForward, DirectionToPlayer);
	float FrontThreshold = FMath::Cos(FMath::DegreesToRadians(70.0f));

	bOutAngleValid = true;
	return Dot < FrontThreshold;
}

bool AMyPlayer::CheckAssassinationPath()
{
	if (!IsValid(Enemy) || !GetWorld())
	{
		return false;
	}

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);  
	Params.AddIgnoredActor(Enemy); 

	FHitResult Hit;

	const bool bBlocked = GetWorld()->LineTraceSingleByChannel(
		Hit,
		GetActorLocation(),        
		Enemy->GetActorLocation(), 
		ECC_Visibility,
		Params
	);

	return !bBlocked;
}

void AMyPlayer::UpdatePlayerState(EAlertState EnemyAlertState)
{
	if (!IsValid(CharacterStateComponent)
		|| !CharacterStateComponent->IsAlive())
	{
		return;
	}
	
	if (EnemyAlertState == EAlertState::Alerted)
	{
		if (!CharacterStateComponent->IsDetected())
		{
			CharacterStateComponent->SetStealthState(EStealthState::Detected);
			UE_LOG(LogTemp, Log, TEXT("%s: Hidden -> Detected"), *GetName());
		}
	}
	else if (CharacterStateComponent->IsDetected())
	{
		CharacterStateComponent->SetStealthState(EStealthState::Hidden);
		UE_LOG(LogTemp, Log, TEXT("%s: Detected -> Hidden"), *GetName());
	}
}

