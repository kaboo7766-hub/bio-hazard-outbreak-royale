#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "OutbreakInfectedAIController.generated.h"

UCLASS()
class OUTBREAKROYALE_API AOutbreakInfectedAIController : public AAIController
{
    GENERATED_BODY()

public:
    AOutbreakInfectedAIController();
protected:
    virtual void OnPossess(APawn* InPawn) override;
    void UpdateTargeting();

    UPROPERTY(EditDefaultsOnly, Category="AI")
    float DetectionRange = 1800.0f;
    UPROPERTY(EditDefaultsOnly, Category="AI")
    float UpdateInterval = 0.45f;
    FTimerHandle UpdateTimer;
};