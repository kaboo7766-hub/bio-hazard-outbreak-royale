#include "OutbreakHealthComponent.h"
#include "GameFramework/Actor.h"

UOutbreakHealthComponent::UOutbreakHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UOutbreakHealthComponent::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
    if (AActor* Owner = GetOwner())
        Owner->OnTakeAnyDamage.AddDynamic(this, &UOutbreakHealthComponent::HandleOwnerDamage);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void UOutbreakHealthComponent::HandleOwnerDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
    if (bDead || Damage <= 0.0f) return;
    CurrentHealth = FMath::Clamp(CurrentHealth - Damage, 0.0f, MaxHealth);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
    if (CurrentHealth <= 0.0f)
    {
        bDead = true;
        OnDeath.Broadcast();
    }
}

void UOutbreakHealthComponent::Heal(float Amount)
{
    if (bDead || Amount <= 0.0f) return;
    CurrentHealth = FMath::Clamp(CurrentHealth + Amount, 0.0f, MaxHealth);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}