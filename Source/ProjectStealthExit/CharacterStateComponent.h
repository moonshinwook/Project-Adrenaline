
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterStateComponent.generated.h"

enum class LifeState : uint8
{
	Alive,
	Dead
};

enum class StealthState : uint8
{
	Hidden,
	Detected
};

enum class AlertState : uint8
{
	Unaware,
	Suspicious,
	Alerted
};

UENUM(BlueprintType)
enum class EActionState : uint8
{
	None,
	Rolling,
	Attacking,
	Assassinating,
	Stunned
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )

class PROJECTSTEALTHEXIT_API UCharacterStateComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UCharacterStateComponent();

protected:

	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
public:
	UPROPERTY(BlueprintReadWrite)
	bool bIsAssassinated = false;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	EActionState CurrentActionState = EActionState::None;
public:
	bool IsAlive() const;
	bool IsDetected() const;
	bool IsAlerted() const;
	AlertState GetAlertState() const { return CurrentAlertState; }

	void MarkDead();
	void SetAlertState(AlertState NewState);
	void SetStealthState(StealthState NewState);

private:
	LifeState CurrentLifeState = LifeState::Alive;
	StealthState CurrentStealthState = StealthState::Hidden;
	AlertState CurrentAlertState = AlertState::Unaware;

};
