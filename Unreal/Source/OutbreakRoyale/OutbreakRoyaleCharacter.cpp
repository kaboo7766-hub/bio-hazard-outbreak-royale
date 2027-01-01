#include "OutbreakRoyaleCharacter.h"
#include "OutbreakSurvivalComponent.h"
#include "OutbreakInventoryComponent.h"
#include "OutbreakWeaponComponent.h"
#include "OutbreakCombatSkillsComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Controller.h"
#include "InputCoreTypes.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

AOutbreakRoyaleCharacter::AOutbreakRoyaleCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    SurvivalComponent = CreateDefaultSubobject<UOutbreakSurvivalComponent>(TEXT("SurvivalComponent"));
    InventoryComponent = CreateDefaultSubobject<UOutbreakInventoryComponent>(TEXT("InventoryComponent"));
    WeaponComponent = CreateDefaultSubobject<UOutbreakWeaponComponent>(TEXT("WeaponComponent"));
    CombatSkillsComponent = CreateDefaultSubobject<UOutbreakCombatSkillsComponent>(TEXT("CombatSkillsComponent"));

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 330.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = false;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;
}

void AOutbreakRoyaleCharacter::BeginPlay()
{
    Super::BeginPlay();
    OnTakeAnyDamage.AddDynamic(this, &AOutbreakRoyaleCharacter::HandleIncomingDamage);
}

void AOutbreakRoyaleCharacter::HandleIncomingDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
    float FinalDamage = Damage;
    if (bIsBlocking && IsBlockingFrom(DamageCauser) && SurvivalComponent && SurvivalComponent->SpendStamina(BlockStaminaCostPerHit))
    {
        FinalDamage *= FMath::Clamp(BlockDamageMultiplier, 0.0f, 1.0f);
    }
    else if (bIsBlocking && (!SurvivalComponent || SurvivalComponent->GetStamina() < BlockStaminaCostPerHit))
    {
        bIsBlocking = false;
    }
    if (SurvivalComponent) SurvivalComponent->ApplyDamage(FinalDamage);
}

void AOutbreakRoyaleCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &AOutbreakRoyaleCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &AOutbreakRoyaleCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &AOutbreakRoyaleCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &AOutbreakRoyaleCharacter::LookUp);
    PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AOutbreakRoyaleCharacter::StartSprint);
    PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AOutbreakRoyaleCharacter::StopSprint);
    PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &AOutbreakRoyaleCharacter::FireWeapon);
    PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &AOutbreakRoyaleCharacter::ReloadWeapon);
    PlayerInputComponent->BindAction("Melee", IE_Pressed, this, &AOutbreakRoyaleCharacter::MeleeAttack);
    PlayerInputComponent->BindAction("Dodge", IE_Pressed, this, &AOutbreakRoyaleCharacter::Dodge);
    PlayerInputComponent->BindAction("Block", IE_Pressed, this, &AOutbreakRoyaleCharacter::StartBlock);
    PlayerInputComponent->BindAction("Block", IE_Released, this, &AOutbreakRoyaleCharacter::StopBlock);
}

void AOutbreakRoyaleCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
        AddMovementInput(FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::X), Value);
}

void AOutbreakRoyaleCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
        AddMovementInput(FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::Y), Value);
}

void AOutbreakRoyaleCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AOutbreakRoyaleCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
void AOutbreakRoyaleCharacter::StartSprint()
{
    if (SurvivalComponent && SurvivalComponent->CanSprint())
    {
        SurvivalComponent->SetSprinting(true);
        GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
    }
}
void AOutbreakRoyaleCharacter::StopSprint()
{
    if (SurvivalComponent) SurvivalComponent->SetSprinting(false);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AOutbreakRoyaleCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    MeleeCooldown = FMath::Max(0.0f, MeleeCooldown - DeltaSeconds);
    DodgeCooldown = FMath::Max(0.0f, DodgeCooldown - DeltaSeconds);
    if (GetCharacterMovement()->MaxWalkSpeed == SprintSpeed && SurvivalComponent && !SurvivalComponent->CanSprint())
    {
        StopSprint();
    }
}

void AOutbreakRoyaleCharacter::FireWeapon()
{
    if (WeaponComponent) WeaponComponent->Fire();
}

void AOutbreakRoyaleCharacter::ReloadWeapon()
{
    if (WeaponComponent) WeaponComponent->StartReload();
}

void AOutbreakRoyaleCharacter::MeleeAttack()
{
    if (MeleeCooldown > 0.0f || !GetWorld()) return;
    const float AttackDamage = CombatSkillsComponent ? CombatSkillsComponent->GetUnarmedDamage() : MeleeDamage;
    const float AttackCooldown = CombatSkillsComponent ? CombatSkillsComponent->GetUnarmedCooldown() : MeleeAttackInterval;
    if (SurvivalComponent && !SurvivalComponent->SpendStamina(8.0f)) return;
    MeleeCooldown = AttackCooldown;
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 45.0f);
    const FVector Forward = FollowCamera ? FollowCamera->GetForwardVector() : GetActorForwardVector();
    const FVector End = Start + Forward * MeleeRange;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(PlayerMelee), false, this);
    TArray<FHitResult> Hits;
    const FCollisionShape Shape = FCollisionShape::MakeSphere(MeleeRadius);
    const bool bHit = GetWorld()->SweepMultiByChannel(Hits, Start, End, FQuat::Identity, ECC_Pawn, Shape, Params);
    if (!bHit) return;
    TSet<AActor*> DamagedActors;
    for (const FHitResult& Hit : Hits)
    {
        AActor* Target = Hit.GetActor();
        if (!Target || DamagedActors.Contains(Target)) continue;
        DamagedActors.Add(Target);
        UGameplayStatics::ApplyPointDamage(Target, AttackDamage, Forward, Hit, GetController(), this, UDamageType::StaticClass());
    }
}

void AOutbreakRoyaleCharacter::Dodge()
{
    if (DodgeCooldown > 0.0f || !SurvivalComponent || !GetCharacterMovement()) return;
    const float Cost = CombatSkillsComponent ? CombatSkillsComponent->GetDodgeStaminaCost() : 24.0f;
    if (!SurvivalComponent->SpendStamina(Cost)) return;
    FVector Direction = GetLastMovementInputVector().GetSafeNormal();
    if (Direction.IsNearlyZero()) Direction = -GetActorForwardVector();
    LaunchCharacter(Direction * DodgeImpulse + FVector(0.0f, 0.0f, 90.0f), true, true);
    DodgeCooldown = DodgeDuration + 0.35f;
}

void AOutbreakRoyaleCharacter::StartBlock()
{
    if (SurvivalComponent && SurvivalComponent->GetStamina() >= BlockStaminaCostPerHit)
        bIsBlocking = true;
}

void AOutbreakRoyaleCharacter::StopBlock()
{
    bIsBlocking = false;
}

bool AOutbreakRoyaleCharacter::IsBlockingFrom(AActor* DamageCauser) const
{
    if (!DamageCauser) return true;
    const FVector ToAttacker = (DamageCauser->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
    return FVector::DotProduct(GetActorForwardVector(), ToAttacker) >= 0.25f;
}
