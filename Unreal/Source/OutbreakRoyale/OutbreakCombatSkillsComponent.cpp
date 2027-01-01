#include "OutbreakCombatSkillsComponent.h"

UOutbreakCombatSkillsComponent::UOutbreakCombatSkillsComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UOutbreakCombatSkillsComponent::AddSkillPoints(int32 Amount)
{
    if (Amount <= 0) return;
    SkillPoints += Amount;
    OnSkillsChanged.Broadcast();
}

bool UOutbreakCombatSkillsComponent::UpgradeUnarmedCombat()
{
    if (SkillPoints <= 0 || UnarmedRank >= MaxUnarmedRank) return false;
    --SkillPoints;
    ++UnarmedRank;
    OnSkillsChanged.Broadcast();
    return true;
}

float UOutbreakCombatSkillsComponent::GetUnarmedDamage() const
{
    return 35.0f + (UnarmedRank * 7.0f);
}

float UOutbreakCombatSkillsComponent::GetUnarmedCooldown() const
{
    return FMath::Max(0.38f, 0.75f - (UnarmedRank * 0.055f));
}

float UOutbreakCombatSkillsComponent::GetDodgeStaminaCost() const
{
    return FMath::Max(12.0f, 24.0f - (UnarmedRank * 1.5f));
}