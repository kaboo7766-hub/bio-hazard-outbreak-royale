#include "OutbreakMapMarkerComponent.h"
#include "OutbreakMapSubsystem.h"

UOutbreakMapMarkerComponent::UOutbreakMapMarkerComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}
void UOutbreakMapMarkerComponent::OnRegister()
{
    Super::OnRegister();
    if (bShowOnMap && GetWorld())
        if (UOutbreakMapSubsystem* Map = GetWorld()->GetSubsystem<UOutbreakMapSubsystem>())
            Map->RegisterMarker(this);
}
void UOutbreakMapMarkerComponent::OnUnregister()
{
    if (GetWorld())
        if (UOutbreakMapSubsystem* Map = GetWorld()->GetSubsystem<UOutbreakMapSubsystem>())
            Map->UnregisterMarker(this);
    Super::OnUnregister();
}
