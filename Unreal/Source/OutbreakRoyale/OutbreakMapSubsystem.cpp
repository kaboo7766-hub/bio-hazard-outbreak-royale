#include "OutbreakMapSubsystem.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"

void UOutbreakMapSubsystem::RegisterMarker(UOutbreakMapMarkerComponent* Marker)
{
    if (IsValid(Marker)) RegisteredMarkers.AddUnique(Marker);
}
void UOutbreakMapSubsystem::UnregisterMarker(UOutbreakMapMarkerComponent* Marker)
{
    RegisteredMarkers.Remove(Marker);
}
TArray<FOutbreakMapMarkerData> UOutbreakMapSubsystem::GetMapMarkers() const
{
    TArray<FOutbreakMapMarkerData> Result;
    for (const UOutbreakMapMarkerComponent* Marker : RegisteredMarkers)
    {
        if (!IsValid(Marker) || !Marker->bShowOnMap || !Marker->GetOwner()) continue;
        FOutbreakMapMarkerData Data;
        Data.Name = Marker->MarkerName;
        Data.Type = Marker->MarkerType;
        Data.WorldLocation = Marker->GetOwner()->GetActorLocation();
        Result.Add(Data);
    }
    if (bHasWaypoint)
    {
        FOutbreakMapMarkerData Waypoint;
        Waypoint.Name = WaypointLabel;
        Waypoint.Type = EOutbreakMapMarkerType::Objective;
        Waypoint.WorldLocation = WaypointLocation;
        Waypoint.bIsWaypoint = true;
        Result.Add(Waypoint);
    }
    return Result;
}
void UOutbreakMapSubsystem::SetWaypoint(FVector WorldLocation, FText Label)
{
    WaypointLocation = WorldLocation;
    WaypointLabel = Label;
    bHasWaypoint = true;
}
void UOutbreakMapSubsystem::ClearWaypoint()
{
    bHasWaypoint = false;
    WaypointLabel = FText::GetEmpty();
}
TArray<FVector> UOutbreakMapSubsystem::BuildRouteFrom(FVector StartLocation) const
{
    TArray<FVector> Points;
    if (!bHasWaypoint || !GetWorld()) return Points;
    UNavigationPath* Path = UNavigationSystemV1::FindPathToLocationSynchronously(GetWorld(), StartLocation, WaypointLocation);
    if (Path && Path->IsValid()) Points = Path->PathPoints;
    return Points;
}
float UOutbreakMapSubsystem::GetWaypointDistance(FVector FromLocation) const
{
    return bHasWaypoint ? FVector::Distance(FromLocation, WaypointLocation) : -1.f;
}
float UOutbreakMapSubsystem::GetWaypointBearing(FVector FromLocation) const
{
    if (!bHasWaypoint) return 0.f;
    const FVector Delta = WaypointLocation - FromLocation;
    return FMath::RadiansToDegrees(FMath::Atan2(Delta.Y, Delta.X));
}
