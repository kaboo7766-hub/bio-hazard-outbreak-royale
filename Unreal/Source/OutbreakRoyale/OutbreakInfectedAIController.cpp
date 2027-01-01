#include "OutbreakInfectedAIController.h"
#include "Kismet/GameplayStatics.h"
#include "Navigation/PathFollowingComponent.h"
#include "TimerManager.h"

AOutbreakInfectedAIController::AOutbreakInfectedAIController()
{
    bAttachToPawn = true;
}

void AOutbreakInfectedAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    GetWorldTimerManager().SetTimer(UpdateTimer, this, &AOutbreakInfectedAIController::UpdateTargeting, UpdateInterval, true, 0.2f);
}

void AOutbreakInfectedAIController::UpdateTargeting()
{
    APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
    APawn* Controlled = GetPawn();
    if (!Player || !Controlled) return;
    const float Distance = FVector::Dist(Controlled->GetActorLocation(), Player->GetActorLocation());
    if (Distance <= DetectionRange && Distance > 165.0f)
        MoveToActor(Player, 110.0f, true, true, true, nullptr, true);
    else if (Distance > DetectionRange)
        StopMovement();
}