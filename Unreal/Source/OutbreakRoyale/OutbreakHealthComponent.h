#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OutbreakHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOutbreakHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOutbreakDeath);

UCLASS(ClassGroup=(Outbreak), meta=(BlueprintSpawnableComponent))
class OUTBREAKROYALE_API UOutbreakHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOutbreakHealthComponent();
    UFUNCTION(BlueprintCallable, Category="Health") void Heal(float Amount);
    UFUNCTION(BlueprintCallable, Category="Health") float GetHealth() const { return CurrentHealth; }
    UFUNCTION(BlueprintCallable, Category="Health") bool IsDead() const { return bDead; }

    UPROPERTY(BlueprintAssignable, Category="Health") FOutbreakHealthChanged OnHealthChanged;
    UPROPERTY(BlueprintAssignable, Category="Health") FOutbreakDeath OnDeath;

protected:
    virtual void BeginPlay() override;
    UFUNCTION() void HandleOwnerDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Health", meta=(ClampMin="1.0"))
    float MaxHealth = 100.0f;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Health")
    float CurrentHealth = 100.0f;
    bool bDead = false;
};