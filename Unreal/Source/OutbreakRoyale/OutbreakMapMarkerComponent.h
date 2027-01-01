#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OutbreakMapMarkerComponent.generated.h"

UENUM(BlueprintType)
enum class EOutbreakMapMarkerType : uint8 { Objective, Safehouse, Resource, Mission, Companion, Enemy, Custom };

UCLASS(ClassGroup=(Outbreak), meta=(BlueprintSpawnableComponent))
class OUTBREAKROYALE_API UOutbreakMapMarkerComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UOutbreakMapMarkerComponent();
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Map") FText MarkerName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Map") EOutbreakMapMarkerType MarkerType = EOutbreakMapMarkerType::Custom;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Map") bool bShowOnMap = true;
protected:
    virtual void OnRegister() override;
    virtual void OnUnregister() override;
};
