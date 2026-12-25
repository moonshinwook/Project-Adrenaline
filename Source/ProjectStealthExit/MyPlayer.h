
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CharacterStateComponent.h"
#include "MyPlayer.generated.h"

class UCharacterStateComponent;
class UCombatComponent;
class AMyEnemy;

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

};
