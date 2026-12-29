
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CharacterStateComponent.h"
#include "MyPlayer.generated.h"

class UCharacterStateComponent;
class UCombatComponent;
class AMyEnemy;
class UHealthComponent;

UCLASS()
class PROJECTSTEALTHEXIT_API AMyPlayer : public ACharacter
{
	GENERATED_BODY()
	
public:
	AMyPlayer();
private:
	UPROPERTY()
	TObjectPtr<UCharacterStateComponent> CharacterStateComponent;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
		Category = "Combat",
		meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCombatComponent> CombatComponent;
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
		Category = "Health",
		meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UHealthComponent> HealthComponent;
public:
	UFUNCTION(BlueprintCallable)
	bool BeginAssassination();
	UFUNCTION(BlueprintCallable)
	bool SetAssassinationCollisionIgnored(bool Ignore);
	UFUNCTION(BlueprintCallable)
	void EndAssassination();
	UFUNCTION(BlueprintCallable)
	bool CanProcessActionInput();
public:
	bool CheckDistanceToEnemy();
	bool CheckAssassinationAngle();
	bool CheckAssassinationAngle(const AMyEnemy* TargetEnemy, bool& bOutAngleValid) const;
	bool CheckAssassinationPath();
	void UpdatePlayerState(EAlertState EnemyAlertState);
	UCharacterStateComponent* GetCharacterStateComponent() const { return CharacterStateComponent.Get(); }
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Assassination", meta = (ClampMin = "0.0"))
	float AssassinationRange = 150.0f;
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Assassination")
	AMyEnemy* Enemy = nullptr;
	UPROPERTY(BlueprintReadOnly, Category = "Assassination")
	bool bIsAssassinating = false;
protected:
	virtual void BeginPlay() override;
public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
public:
	UFUNCTION(BlueprintCallable, Category = "Combat|MotionWarping")
	bool GetAttackWarpTransform(
		FVector& OutLocation,
		FRotator& OutRotation
	);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,
		Category = "Combat|MotionWarping")
	TArray<FVector> AttackWarpOffsets =
	{
		FVector(75.f, 0.f, 0.f), 
		FVector(75.f, 0.f, 0.f), 
		FVector(75.f, 0.f, 0.f)  
	};
};
