#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OutbreakSurvivalComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOutbreakSurvivalChanged);

UCLASS(ClassGroup=(Outbreak), meta=(BlueprintSpawnableComponent))
class OUTBREAKROYALE_API UOutbreakSurvivalComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOutbreakSurvivalComponent();

    UPROPERTY(BlueprintAssignable, Category="Survival")
    FOutbreakSurvivalChanged OnSurvivalChanged;

    UFUNCTION(BlueprintPure, Category="Survival")
    float GetHealth() const { return Health; }
    UFUNCTION(BlueprintPure, Category="Survival")
    float GetStamina() const { return Stamina; }
    UFUNCTION(BlueprintPure, Category="Survival")
    float GetHunger() const { return Hunger; }
    UFUNCTION(BlueprintPure, Category="Survival")
    float GetThirst() const { return Thirst; }
    UFUNCTION(BlueprintPure, Category="Survival")
    bool CanSprint() const { return Health > 0.0f && Stamina > 1.0f; }

    UFUNCTION(BlueprintCallable, Category="Survival")
    void ApplyDamage(float Amount);
    UFUNCTION(BlueprintCallable, Category="Survival")
    void Heal(float Amount);
    UFUNCTION(BlueprintCallable, Category="Survival")
    bool SpendStamina(float Amount);
    UFUNCTION(BlueprintCallable, Category="Survival")
    void SetSprinting(bool bNewSprinting);
    UFUNCTION(BlueprintCallable, Category="Survival")
    void RestoreStamina(float Amount);
    UFUNCTION(BlueprintCallable, Category="Survival")
    void ConsumeFood(float HungerRestore, float ThirstRestore);
    UFUNCTION(BlueprintCallable, Category="Survival")
    void SetSurvivalRates(float HungerLossPerMinute, float ThirstLossPerMinute);

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Survival|Vitals", meta=(AllowPrivateAccess="true", ClampMin="0.0", ClampMax="100.0"))
    float Health = 100.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Survival|Vitals", meta=(AllowPrivateAccess="true", ClampMin="0.0", ClampMax="100.0"))
    float Stamina = 100.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Survival|Vitals", meta=(AllowPrivateAccess="true", ClampMin="0.0", ClampMax="100.0"))
    float Hunger = 100.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Survival|Vitals", meta=(AllowPrivateAccess="true", ClampMin="0.0", ClampMax="100.0"))
    float Thirst = 100.0f;
    UPROPERTY(EditAnywhere, Category="Survival|Rates", meta=(ClampMin="0.0"))
    float HungerLossPerMinute = 0.8f;
    UPROPERTY(EditAnywhere, Category="Survival|Rates", meta=(ClampMin="0.0"))
    float ThirstLossPerMinute = 1.2f;
    UPROPERTY(EditAnywhere, Category="Survival|Rates", meta=(ClampMin="0.0"))
    float StaminaRegenPerSecond = 18.0f;
    UPROPERTY(EditAnywhere, Category="Survival|Rates", meta=(ClampMin="0.0"))
    float SprintStaminaDrainPerSecond = 22.0f;
    bool bIsSprinting = false;
    UPROPERTY(EditAnywhere, Category="Survival|Rates", meta=(ClampMin="0.0"))
    float StarvationDamagePerSecond = 0.5f;
    UPROPERTY(EditAnywhere, Category="Survival|Rates", meta=(ClampMin="0.0"))
    float DehydrationDamagePerSecond = 1.0f;
};
