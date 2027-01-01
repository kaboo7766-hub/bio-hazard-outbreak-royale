#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OutbreakCombatSkillsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOutbreakCombatSkillsChanged);

UCLASS(ClassGroup=(Outbreak), meta=(BlueprintSpawnableComponent))
class OUTBREAKROYALE_API UOutbreakCombatSkillsComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UOutbreakCombatSkillsComponent();
    UPROPERTY(BlueprintAssignable, Category="Combat Skills") FOutbreakCombatSkillsChanged OnSkillsChanged;
    UFUNCTION(BlueprintCallable, Category="Combat Skills") void AddSkillPoints(int32 Amount);
    UFUNCTION(BlueprintCallable, Category="Combat Skills") bool UpgradeUnarmedCombat();
    UFUNCTION(BlueprintPure, Category="Combat Skills") int32 GetUnarmedRank() const { return UnarmedRank; }
    UFUNCTION(BlueprintPure, Category="Combat Skills") int32 GetSkillPoints() const { return SkillPoints; }
    UFUNCTION(BlueprintPure, Category="Combat Skills") float GetUnarmedDamage() const;
    UFUNCTION(BlueprintPure, Category="Combat Skills") float GetUnarmedCooldown() const;
    UFUNCTION(BlueprintPure, Category="Combat Skills") float GetDodgeStaminaCost() const;
protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat Skills") int32 SkillPoints = 0;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Combat Skills") int32 UnarmedRank = 0;
    UPROPERTY(EditDefaultsOnly, Category="Combat Skills", meta=(ClampMin="1")) int32 MaxUnarmedRank = 5;
};