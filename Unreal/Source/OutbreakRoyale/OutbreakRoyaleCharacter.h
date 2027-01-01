#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OutbreakRoyaleCharacter.generated.h"

class UOutbreakSurvivalComponent;
class UOutbreakInventoryComponent;
class UOutbreakWeaponComponent;
class UOutbreakCombatSkillsComponent;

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
    void MeleeAttack();
    void Dodge();
    void StartBlock();
    void StopBlock();
    bool IsBlockingFrom(AActor* DamageCauser) const;
    float MeleeCooldown = 0.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat|Melee")
    float MeleeDamage = 35.0f;
    UPROPERTY(EditDefaultsOnly, Category="Combat|Melee")
    float MeleeRange = 175.0f;
    UPROPERTY(EditDefaultsOnly, Category="Combat|Melee")
    float MeleeRadius = 48.0f;
    UPROPERTY(EditDefaultsOnly, Category="Combat|Melee")
    float MeleeAttackInterval = 0.75f;
    UPROPERTY(EditDefaultsOnly, Category="Combat|Dodge")
    float DodgeImpulse = 720.0f;
    UPROPERTY(EditDefaultsOnly, Category="Combat|Dodge")
    float DodgeDuration = 0.28f;
    float DodgeCooldown = 0.0f;
    bool bIsBlocking = false;
    UPROPERTY(EditDefaultsOnly, Category="Combat|Defense", meta=(ClampMin="0.0", ClampMax="1.0"))
    float BlockDamageMultiplier = 0.35f;
    UPROPERTY(EditDefaultsOnly, Category="Combat|Defense", meta=(ClampMin="0.0"))
    float BlockStaminaCostPerHit = 6.0f;

    UPROPERTY(VisibleAnywhere, Category="Survival")
    TObjectPtr<UOutbreakSurvivalComponent> SurvivalComponent;

    UPROPERTY(VisibleAnywhere, Category="Inventory")
    TObjectPtr<UOutbreakInventoryComponent> InventoryComponent;

    UPROPERTY(VisibleAnywhere, Category="Weapon")
    TObjectPtr<UOutbreakWeaponComponent> WeaponComponent;

    UPROPERTY(VisibleAnywhere, Category="Combat|Skills")
    TObjectPtr<UOutbreakCombatSkillsComponent> CombatSkillsComponent;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category="Movement|Performance")
    float WalkSpeed = 360.0f;

    UPROPERTY(EditDefaultsOnly, Category="Movement|Performance")
    float SprintSpeed = 560.0f;
};
