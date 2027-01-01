#include "OutbreakWeaponComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Controller.h"
#include "GameFramework/DamageType.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

UOutbreakWeaponComponent::UOutbreakWeaponComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UOutbreakWeaponComponent::BeginPlay()
{
    Super::BeginPlay();
    MagazineCapacity = FMath::Max(1, MagazineCapacity);
    MagazineAmmo = FMath::Clamp(MagazineAmmo, 0, MagazineCapacity);
    ReserveAmmo = FMath::Max(0, ReserveAmmo);
}

bool UOutbreakWeaponComponent::Fire()
{
    AActor* OwnerActor = GetOwner();
    APawn* OwnerPawn = Cast<APawn>(OwnerActor);
    if (!OwnerActor || !OwnerPawn || !OwnerPawn->GetController() || bIsReloading) return false;
    if (MagazineAmmo <= 0)
    {
        StartReload();
        return false;
    }

    const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
    if (Now - LastFireTime < FireInterval) return false;
    LastFireTime = Now;
    --MagazineAmmo;

    FVector ViewLocation;
    FRotator ViewRotation;
    OwnerPawn->GetController()->GetPlayerViewPoint(ViewLocation, ViewRotation);
    const FVector TraceEnd = ViewLocation + ViewRotation.Vector() * TraceRange;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(OutbreakWeaponTrace), true, OwnerActor);
    FHitResult Hit;
    const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, TraceEnd, ECC_Visibility, Params);

    if (bHit && Hit.GetActor())
    {
        UGameplayStatics::ApplyPointDamage(Hit.GetActor(), Damage, ViewRotation.Vector(), Hit,
            OwnerPawn->GetController(), OwnerActor, UDamageType::StaticClass());
    }
    OnWeaponChanged.Broadcast();
    OnWeaponFired.Broadcast(Hit);
    return true;
}

void UOutbreakWeaponComponent::StartReload()
{
    if (bIsReloading || MagazineAmmo >= MagazineCapacity || ReserveAmmo <= 0 || !GetWorld()) return;
    bIsReloading = true;
    OnWeaponChanged.Broadcast();
    GetWorld()->GetTimerManager().SetTimer(ReloadTimerHandle, this, &UOutbreakWeaponComponent::FinishReload, ReloadDuration, false);
}

void UOutbreakWeaponComponent::FinishReload()
{
    const int32 Needed = MagazineCapacity - MagazineAmmo;
    const int32 Loaded = FMath::Min(Needed, ReserveAmmo);
    MagazineAmmo += Loaded;
    ReserveAmmo -= Loaded;
    bIsReloading = false;
    OnWeaponChanged.Broadcast();
}

void UOutbreakWeaponComponent::AddReserveAmmo(int32 Amount)
{
    if (Amount <= 0) return;
    ReserveAmmo += Amount;
    OnWeaponChanged.Broadcast();
}
