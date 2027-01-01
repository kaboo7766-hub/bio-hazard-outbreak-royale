#include "OutbreakSurvivalComponent.h"

UOutbreakSurvivalComponent::UOutbreakSurvivalComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UOutbreakSurvivalComponent::BeginPlay()
{
    Super::BeginPlay();
    Health = FMath::Clamp(Health, 0.0f, 100.0f);
    Stamina = FMath::Clamp(Stamina, 0.0f, 100.0f);
    Hunger = FMath::Clamp(Hunger, 0.0f, 100.0f);
    Thirst = FMath::Clamp(Thirst, 0.0f, 100.0f);
}

void UOutbreakSurvivalComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    if (DeltaTime <= 0.0f || Health <= 0.0f) return;

    const float OldHunger = Hunger;
    const float OldThirst = Thirst;
    const float OldStamina = Stamina;
    Hunger = FMath::Max(0.0f, Hunger - HungerLossPerMinute * DeltaTime / 60.0f);
    Thirst = FMath::Max(0.0f, Thirst - ThirstLossPerMinute * DeltaTime / 60.0f);
    if (bIsSprinting)
    {
        Stamina = FMath::Max(0.0f, Stamina - SprintStaminaDrainPerSecond * DeltaTime);
        if (Stamina <= 0.0f) bIsSprinting = false;
    }
    else
    {
        Stamina = FMath::Min(100.0f, Stamina + StaminaRegenPerSecond * DeltaTime);
    }

    if (Hunger <= 0.0f) Health = FMath::Max(0.0f, Health - StarvationDamagePerSecond * DeltaTime);
    if (Thirst <= 0.0f) Health = FMath::Max(0.0f, Health - DehydrationDamagePerSecond * DeltaTime);

    if (!FMath::IsNearlyEqual(OldHunger, Hunger) || !FMath::IsNearlyEqual(OldThirst, Thirst) ||
        !FMath::IsNearlyEqual(OldStamina, Stamina)) OnSurvivalChanged.Broadcast();
}

void UOutbreakSurvivalComponent::ApplyDamage(float Amount)
{
    if (Amount <= 0.0f) return;
    Health = FMath::Max(0.0f, Health - Amount);
    OnSurvivalChanged.Broadcast();
}

void UOutbreakSurvivalComponent::Heal(float Amount)
{
    if (Amount <= 0.0f || Health <= 0.0f) return;
    Health = FMath::Min(100.0f, Health + Amount);
    OnSurvivalChanged.Broadcast();
}

bool UOutbreakSurvivalComponent::SpendStamina(float Amount)
{
    if (Amount <= 0.0f) return true;
    if (Stamina < Amount || Health <= 0.0f) return false;
    Stamina = FMath::Max(0.0f, Stamina - Amount);
    OnSurvivalChanged.Broadcast();
    return true;
}

void UOutbreakSurvivalComponent::RestoreStamina(float Amount)
{
    if (Amount <= 0.0f) return;
    Stamina = FMath::Min(100.0f, Stamina + Amount);
    OnSurvivalChanged.Broadcast();
}

void UOutbreakSurvivalComponent::ConsumeFood(float HungerRestore, float ThirstRestore)
{
    Hunger = FMath::Clamp(Hunger + FMath::Max(0.0f, HungerRestore), 0.0f, 100.0f);
    Thirst = FMath::Clamp(Thirst + FMath::Max(0.0f, ThirstRestore), 0.0f, 100.0f);
    OnSurvivalChanged.Broadcast();
}

void UOutbreakSurvivalComponent::SetSurvivalRates(float NewHungerLossPerMinute, float NewThirstLossPerMinute)
{
    HungerLossPerMinute = FMath::Max(0.0f, NewHungerLossPerMinute);
    ThirstLossPerMinute = FMath::Max(0.0f, NewThirstLossPerMinute);
}

void UOutbreakSurvivalComponent::SetSprinting(bool bNewSprinting)
{
    bIsSprinting = bNewSprinting && CanSprint();
}
