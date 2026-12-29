
#include "HealthComponent.h"


UHealthComponent::UHealthComponent()
{

}

void UHealthComponent::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	if (Damage <= 0.f || CurrentHealth <= 0.f)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(
		CurrentHealth - Damage,
		0.f,
		MaxHealth
	);

	UE_LOG(LogTemp, Log,
		TEXT("%s : Damage %.0f / Health %.0f / %.0f"),
		*GetNameSafe(DamagedActor),
		Damage,
		CurrentHealth,
		MaxHealth);

}



void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;

	UE_LOG(LogTemp, Log,
		TEXT("%s : Health %.0f / %.0f"),
		*GetNameSafe(GetOwner()),
		CurrentHealth,
		MaxHealth);

	if (AActor* Owner = GetOwner())
	{
		Owner->OnTakeAnyDamage.AddDynamic(
			this,
			&UHealthComponent::HandleTakeAnyDamage
		);
	}
}

