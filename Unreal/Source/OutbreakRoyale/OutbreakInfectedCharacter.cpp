#include "OutbreakInfectedCharacter.h"
#include "OutbreakInfectedAIController.h"
#include "OutbreakHealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AOutbreakInfectedCharacter::AOutbreakInfectedCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    HealthComponent = CreateDefaultSubobject<UOutbreakHealthComponent>(TEXT("HealthComponent"));
    GetCharacterMovement()->MaxWalkSpeed = 250.0f;
    AIControllerClass = AOutbreakInfectedAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void AOutbreakInfectedCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (HealthComponent)
        HealthComponent->OnDeath.AddDynamic(this, &AOutbreakInfectedCharacter::HandleDeath);
}

void AOutbreakInfectedCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (AttackCooldown > 0.0f) AttackCooldown -= DeltaSeconds;
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player || !HealthComponent || HealthComponent->IsDead()) return;
    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    if (Distance <= AttackRange && AttackCooldown <= 0.0f) TryAttack();
}

void AOutbreakInfectedCharacter::TryAttack()
{
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!Player) return;
    const float Distance = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
    if (Distance > AttackRange) return;
    AttackCooldown = AttackInterval;
    UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this, UDamageType::StaticClass());
}

void AOutbreakInfectedCharacter::HandleDeath()
{
    GetCharacterMovement()->DisableMovement();
    SetActorEnableCollision(false);
    SetLifeSpan(4.0f);
}