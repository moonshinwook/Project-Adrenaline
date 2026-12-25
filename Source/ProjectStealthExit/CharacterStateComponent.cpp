// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterStateComponent.h"

// Sets default values for this component's properties
UCharacterStateComponent::UCharacterStateComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UCharacterStateComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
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

