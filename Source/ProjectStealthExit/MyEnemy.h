

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyEnemy.generated.h"

class UCharacterStateComponent;
class AMyPlayer;
class UHealthComponent;

UCLASS()
class PROJECTSTEALTHEXIT_API AMyEnemy : public ACharacter
{
	GENERATED_BODY()
	
public:
	
	AMyEnemy();
private:
	UPROPERTY()
	TObjectPtr<AMyPlayer> Player;
	float ContinuousDetectionTime = 0.0f;
	bool CanSeePlayer() const;
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
		Category = "Health",
		meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UHealthComponent> HealthComponent;
public:
	UPROPERTY()
	TObjectPtr<UCharacterStateComponent> CharacterStateComponent;
	UFUNCTION(BlueprintCallable, Category = "State")
	void MarkDead();
	UFUNCTION(BlueprintCallable)
	void EnableRagdoll();
protected:
	
	virtual void BeginPlay() override;

public:
	void UpdateEnemyState(float DeltaTime);

public:	
	
	virtual void Tick(float DeltaTime) override;

	
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
