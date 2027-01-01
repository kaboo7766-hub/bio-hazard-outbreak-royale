#include "OutbreakWorldPickup.h"
#include "OutbreakInventoryComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"

AOutbreakWorldPickup::AOutbreakWorldPickup()
{
    PrimaryActorTick.bCanEverTick = false;
    PickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PickupSphere"));
    SetRootComponent(PickupSphere);
    PickupSphere->InitSphereRadius(115.0f);
    PickupSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    PickupSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    PickupSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    PickupSphere->OnComponentBeginOverlap.AddDynamic(this, &AOutbreakWorldPickup::HandleOverlap);

    PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
    PickupMesh->SetupAttachment(PickupSphere);
    PickupMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AOutbreakWorldPickup::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor) return;
    UOutbreakInventoryComponent* Inventory = OtherActor->FindComponentByClass<UOutbreakInventoryComponent>();
    if (!Inventory) return;
    const int32 Added = Inventory->AddItem(ItemId, DisplayName, Quantity, MaxStack, UnitWeight);
    if (Added >= Quantity) Destroy();
    else if (Added > 0) Quantity -= Added;
}
