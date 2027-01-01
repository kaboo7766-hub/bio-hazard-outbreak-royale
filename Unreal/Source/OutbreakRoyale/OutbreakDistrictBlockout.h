#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OutbreakDistrictBlockout.generated.h"
class UInstancedStaticMeshComponent;
UCLASS()
class OUTBREAKROYALE_API AOutbreakDistrictBlockout : public AActor
{
    GENERATED_BODY()
public:
    AOutbreakDistrictBlockout();
protected:
    virtual void OnConstruction(const FTransform& Transform) override;
private:
    UPROPERTY(VisibleAnywhere, Category="District") TObjectPtr<UInstancedStaticMeshComponent> Ground;
    UPROPERTY(VisibleAnywhere, Category="District") TObjectPtr<UInstancedStaticMeshComponent> Roads;
    UPROPERTY(VisibleAnywhere, Category="District") TObjectPtr<UInstancedStaticMeshComponent> Buildings;
    UPROPERTY(VisibleAnywhere, Category="District") TObjectPtr<UInstancedStaticMeshComponent> Rubble;
    UPROPERTY(VisibleAnywhere, Category="District|Vehicles") TObjectPtr<UInstancedStaticMeshComponent> VehicleBodies;
    UPROPERTY(VisibleAnywhere, Category="District|Vehicles") TObjectPtr<UInstancedStaticMeshComponent> VehicleCabins;
    UPROPERTY(VisibleAnywhere, Category="District|Vehicles") TObjectPtr<UInstancedStaticMeshComponent> VehicleWheels;
    UPROPERTY(EditAnywhere, Category="District|Blockout", meta=(ClampMin="0.5", ClampMax="2.0")) float LayoutScale = 1.0f;
    void AddBox(UInstancedStaticMeshComponent* Component, const FVector& Location, const FVector& Scale, float Yaw = 0.0f) const;
};
