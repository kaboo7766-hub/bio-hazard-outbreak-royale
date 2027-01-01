#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OutbreakRoyaleCharacter.generated.h"

class UOutbreakSurvivalComponent;
class UOutbreakInventoryComponent;
class UOutbreakWeaponComponent;

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class OUTBREAKROYALE_API AOutbreakRoyaleCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AOutbreakRoyaleCharacter();

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void BeginPlay() override;
    UFUNCTION() void HandleIncomingDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartSprint();
    void StopSprint();
    void FireWeapon();
    void ReloadWeapon();

    UPROPERTY(VisibleAnywhere, Category="Survival")
    TObjectPtr<UOutbreakSurvivalComponent> SurvivalComponent;

    UPROPERTY(VisibleAnywhere, Category="Inventory")
    TObjectPtr<UOutbreakInventoryComponent> InventoryComponent;

    UPROPERTY(VisibleAnywhere, Category="Weapon")
    TObjectPtr<UOutbreakWeaponComponent> WeaponComponent;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category="Movement|Performance")
    float WalkSpeed = 360.0f;

    UPROPERTY(EditDefaultsOnly, Category="Movement|Performance")
    float SprintSpeed = 560.0f;
};
