
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CharacterStateComponent.generated.h"

enum class ELifeState : uint8
{
	Alive,
	Dead
};

enum class EStealthState : uint8
{
	Hidden,
	Detected
};

enum class EAlertState : uint8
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
	EAlertState GetAlertState() const { return CurrentAlertState; }

	void MarkDead();
	void SetAlertState(EAlertState NewState);
	void SetStealthState(EStealthState NewState);
public:
	bool CanStartAction() const;

	bool TryBeginAction(EActionState NewActionState);

	void EndAction(EActionState ExpectedActionState);

	EActionState GetActionState() const
	{
		return CurrentActionState;
	}
private:
	ELifeState CurrentLifeState = ELifeState::Alive;
	EStealthState CurrentStealthState = EStealthState::Hidden;
	EAlertState CurrentAlertState = EAlertState::Unaware;

};
