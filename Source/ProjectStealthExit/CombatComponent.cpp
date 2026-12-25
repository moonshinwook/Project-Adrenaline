#include "CombatComponent.h"
#include "CharacterStateComponent.h"
#include "GameFramework/Actor.h"

UCombatComponent::UCombatComponent()
{

	PrimaryComponentTick.bCanEverTick = false;


}



void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();

	if (!IsValid(Owner))
	{
		return;
	}
	
    CharacterStateComponent =
        Owner->FindComponentByClass<UCharacterStateComponent>();

    if (!IsValid(CharacterStateComponent))
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT("%s: CharacterStateComponent를 찾을 수 없습니다."),
            *GetNameSafe(Owner)
        );

        return;
    }

}

bool UCombatComponent::BeginAttack()
{
    if (!IsValid(CharacterStateComponent))
    {
        return false;
    }

    if (!CharacterStateComponent->TryBeginAction(
        EActionState::Attacking))
    {
        return false;
    }

    CurrentAttackIndex = 1;
    bComboWindowOpen = false;
    bAttackBuffered = false;

    return true;
}

void UCombatComponent::EndAttack()
{
    CurrentAttackIndex = 0;
    bComboWindowOpen = false;
    bAttackBuffered = false;

    if (IsValid(CharacterStateComponent))
    {
        CharacterStateComponent->EndAction(
            EActionState::Attacking);
    }
}

bool UCombatComponent::IsAttacking() const
{
    return IsValid(CharacterStateComponent)
        && CharacterStateComponent->GetActionState()
        == EActionState::Attacking;
}

void UCombatComponent::OpenComboWindow()
{
    if (!IsAttacking() || !CharacterStateComponent->IsAlive())
    {
        return;
    }

    if (CurrentAttackIndex <= 0 ||
        CurrentAttackIndex >= MaxComboCount)
    {
        return;
    }

    bComboWindowOpen = true;
}

void UCombatComponent::CloseComboWindow()
{
    bComboWindowOpen = false;
}

bool UCombatComponent::BufferAttackInput()
{
    if (!IsAttacking() || !CharacterStateComponent->IsAlive())
    {
        return false;
    }

    if (!bComboWindowOpen)
    {
        return false;
    }

    if (CurrentAttackIndex <= 0 ||
        CurrentAttackIndex >= MaxComboCount)
    {
        return false;
    }

    if (bAttackBuffered)
    {
        return false;
    }

    bAttackBuffered = true;

    return true;
}

bool UCombatComponent::TryAdvanceCombo()
{
    if (!IsAttacking() || !CharacterStateComponent->IsAlive())
    {
        return false;
    }

    if (bComboWindowOpen)
    {
        return false;
    }

    if (!bAttackBuffered)
    {
        return false;
    }

    if (CurrentAttackIndex <= 0 ||
        CurrentAttackIndex >= MaxComboCount)
    {
        return false;
    }

    bAttackBuffered = false;

    ++CurrentAttackIndex;

    return true;
}


