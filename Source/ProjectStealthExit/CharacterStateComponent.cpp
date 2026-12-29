
#include "CharacterStateComponent.h"


UCharacterStateComponent::UCharacterStateComponent()
{

	PrimaryComponentTick.bCanEverTick = false;


}



void UCharacterStateComponent::BeginPlay()
{
	Super::BeginPlay();


	
}



void UCharacterStateComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	
}

bool UCharacterStateComponent::IsAlive() const
{
	return CurrentLifeState == ELifeState::Alive;
}

bool UCharacterStateComponent::IsDetected() const
{
	return CurrentStealthState == EStealthState::Detected;
}

bool UCharacterStateComponent::IsAlerted() const
{
	return CurrentAlertState == EAlertState::Alerted;
}

void UCharacterStateComponent::MarkDead()
{
	CurrentLifeState = ELifeState::Dead;
}

void UCharacterStateComponent::SetAlertState(EAlertState NewState)
{
	CurrentAlertState = NewState;
}

void UCharacterStateComponent::SetStealthState(EStealthState NewState)
{
	CurrentStealthState = NewState;
}

bool UCharacterStateComponent::CanStartAction() const
{
	return IsAlive() && CurrentActionState == EActionState::None;
}

bool UCharacterStateComponent::TryBeginAction(EActionState NewActionState)
{
	if (NewActionState == EActionState::None)
	{
		return false;
	}

	if (!CanStartAction())
	{
		return false;
	}

	CurrentActionState = NewActionState;

	return true;
}

void UCharacterStateComponent::EndAction(EActionState ExpectedActionState)
{
	if (CurrentActionState != ExpectedActionState)
	{
		return;
	}

	CurrentActionState = EActionState::None;
}

