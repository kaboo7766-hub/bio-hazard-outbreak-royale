#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OutbreakWorldPickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

UCLASS()
class OUTBREAKROYALE_API AOutbreakWorldPickup : public AActor
{
    GENERATED_BODY()

public:
    AOutbreakWorldPickup();

protected:
    UFUNCTION()
    void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UPROPERTY(VisibleAnywhere, Category="Pickup")
    TObjectPtr<USphereComponent> PickupSphere;
    UPROPERTY(VisibleAnywhere, Category="Pickup")
    TObjectPtr<UStaticMeshComponent> PickupMesh;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup")
    FName ItemId = TEXT("Scrap");
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup")
    FText DisplayName = FText::FromString(TEXT("Scrap"));
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup", meta=(ClampMin="1"))
    int32 Quantity = 1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup", meta=(ClampMin="1"))
    int32 MaxStack = 20;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup", meta=(ClampMin="0.0"))
    float UnitWeight = 0.25f;
};
