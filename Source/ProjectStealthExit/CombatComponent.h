#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

class UCharacterStateComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROJECTSTEALTHEXIT_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UCombatComponent();

protected:

	virtual void BeginPlay() override;

private:
	UPROPERTY(Transient)
	TObjectPtr<UCharacterStateComponent> CharacterStateComponent;

public:
    UFUNCTION(BlueprintCallable, Category = "Combat|Attack")
    bool BeginAttack();

    UFUNCTION(BlueprintCallable, Category = "Combat|Attack")
    void EndAttack();

    UFUNCTION(BlueprintPure, Category = "Combat|Attack")
    bool IsAttacking() const;
public:
    UFUNCTION(BlueprintCallable, Category = "Combat|Combo")
    void OpenComboWindow();

    UFUNCTION(BlueprintCallable, Category = "Combat|Combo")
    void CloseComboWindow();

    UFUNCTION(BlueprintCallable, Category = "Combat|Combo")
    bool BufferAttackInput();

    UFUNCTION(BlueprintCallable, Category = "Combat|Combo")
    bool TryAdvanceCombo();
private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Combat|Combo",
        meta = (AllowPrivateAccess = "true"))
    int32 CurrentAttackIndex = 0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,
        Category = "Combat|Combo",
        meta = (AllowPrivateAccess = "true",
            ClampMin = "1", ClampMax = "3"))
    int32 MaxComboCount = 3;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Combat|Combo",
        meta = (AllowPrivateAccess = "true"))
    bool bComboWindowOpen = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
        Category = "Combat|Combo",
        meta = (AllowPrivateAccess = "true"))
    bool bAttackBuffered = false;
public:
    int32 GetCurrentAttackIndex() const
    {
        return CurrentAttackIndex;
    }
};
