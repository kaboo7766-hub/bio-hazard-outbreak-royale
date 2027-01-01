#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OutbreakInfectedCharacter.generated.h"

class UOutbreakHealthComponent;

UCLASS()
class OUTBREAKROYALE_API AOutbreakInfectedCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AOutbreakInfectedCharacter();
    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void BeginPlay() override;
    UFUNCTION() void HandleDeath();
    void TryAttack();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Infected")
    TObjectPtr<UOutbreakHealthComponent> HealthComponent;
    UPROPERTY(EditDefaultsOnly, Category="Infected|Combat")
    float DetectionRange = 1800.0f;
    UPROPERTY(EditDefaultsOnly, Category="Infected|Combat")
    float AttackRange = 145.0f;
    UPROPERTY(EditDefaultsOnly, Category="Infected|Combat")
    float AttackDamage = 12.0f;
    UPROPERTY(EditDefaultsOnly, Category="Infected|Combat")
    float AttackInterval = 1.4f;
    UPROPERTY(EditDefaultsOnly, Category="Infected|Combat")
    float AttackCooldown = 0.0f;
};