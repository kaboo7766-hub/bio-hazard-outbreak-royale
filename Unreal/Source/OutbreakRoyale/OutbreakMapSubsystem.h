#pragma once
#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "OutbreakMapMarkerComponent.h"
#include "OutbreakMapSubsystem.generated.h"

USTRUCT(BlueprintType)
struct FOutbreakMapMarkerData
{
    GENERATED_BODY()
    UPROPERTY(BlueprintReadOnly) FText Name;
    UPROPERTY(BlueprintReadOnly) EOutbreakMapMarkerType Type = EOutbreakMapMarkerType::Custom;
    UPROPERTY(BlueprintReadOnly) FVector WorldLocation = FVector::ZeroVector;
    UPROPERTY(BlueprintReadOnly) bool bIsWaypoint = false;
};

UCLASS()
class OUTBREAKROYALE_API UOutbreakMapSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()
public:
    void RegisterMarker(UOutbreakMapMarkerComponent* Marker);
    void UnregisterMarker(UOutbreakMapMarkerComponent* Marker);
    UFUNCTION(BlueprintCallable, Category="Outbreak|Map") TArray<FOutbreakMapMarkerData> GetMapMarkers() const;
    UFUNCTION(BlueprintCallable, Category="Outbreak|Map") void SetWaypoint(FVector WorldLocation, FText Label);
    UFUNCTION(BlueprintCallable, Category="Outbreak|Map") void ClearWaypoint();
    UFUNCTION(BlueprintPure, Category="Outbreak|Map") bool HasWaypoint() const { return bHasWaypoint; }
    UFUNCTION(BlueprintPure, Category="Outbreak|Map") FVector GetWaypointLocation() const { return WaypointLocation; }
    UFUNCTION(BlueprintCallable, Category="Outbreak|Map") TArray<FVector> BuildRouteFrom(FVector StartLocation) const;
    UFUNCTION(BlueprintPure, Category="Outbreak|Map") float GetWaypointDistance(FVector FromLocation) const;
    UFUNCTION(BlueprintPure, Category="Outbreak|Map") float GetWaypointBearing(FVector FromLocation) const;
private:
    UPROPERTY() TArray<TObjectPtr<UOutbreakMapMarkerComponent>> RegisteredMarkers;
    UPROPERTY() bool bHasWaypoint = false;
    UPROPERTY() FVector WaypointLocation = FVector::ZeroVector;
    UPROPERTY() FText WaypointLabel;
};
