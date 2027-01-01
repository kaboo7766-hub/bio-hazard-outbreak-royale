#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OutbreakWeaponComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOutbreakWeaponChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOutbreakWeaponFired, const FHitResult&, Hit);

UCLASS(ClassGroup=(Outbreak), meta=(BlueprintSpawnableComponent))
class OUTBREAKROYALE_API UOutbreakWeaponComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOutbreakWeaponComponent();

    UPROPERTY(BlueprintAssignable, Category="Weapon")
    FOutbreakWeaponChanged OnWeaponChanged;
    UPROPERTY(BlueprintAssignable, Category="Weapon")
    FOutbreakWeaponFired OnWeaponFired;

    UFUNCTION(BlueprintCallable, Category="Weapon")
    bool Fire();
    UFUNCTION(BlueprintCallable, Category="Weapon")
    void StartReload();
    UFUNCTION(BlueprintPure, Category="Weapon")
    int32 GetMagazineAmmo() const { return MagazineAmmo; }
    UFUNCTION(BlueprintPure, Category="Weapon")
    int32 GetReserveAmmo() const { return ReserveAmmo; }
    UFUNCTION(BlueprintPure, Category="Weapon")
    bool IsReloading() const { return bIsReloading; }
    UFUNCTION(BlueprintCallable, Category="Weapon")
    void AddReserveAmmo(int32 Amount);

protected:
    virtual void BeginPlay() override;

private:
    void FinishReload();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon|Tuning", meta=(AllowPrivateAccess="true", ClampMin="1"))
    int32 MagazineCapacity = 30;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon|Tuning", meta=(AllowPrivateAccess="true", ClampMin="0"))
    int32 MagazineAmmo = 30;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon|Tuning", meta=(AllowPrivateAccess="true", ClampMin="0"))
    int32 ReserveAmmo = 90;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon|Tuning", meta=(AllowPrivateAccess="true", ClampMin="0.1"))
    float Damage = 24.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon|Tuning", meta=(AllowPrivateAccess="true", ClampMin="0.05"))
    float FireInterval = 0.12f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon|Tuning", meta=(AllowPrivateAccess="true", ClampMin="100.0"))
    float TraceRange = 12000.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Weapon|Tuning", meta=(AllowPrivateAccess="true", ClampMin="0.1"))
    float ReloadDuration = 2.1f;
    bool bIsReloading = false;
    float LastFireTime = -1000.0f;
    FTimerHandle ReloadTimerHandle;
};
