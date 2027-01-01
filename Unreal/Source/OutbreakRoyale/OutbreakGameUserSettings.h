#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "OutbreakGameUserSettings.generated.h"

UENUM(BlueprintType)
enum class EOutbreakQualityCategory : uint8
{
    ViewDistance, AntiAliasing, Shadows, GlobalIllumination,
    Reflections, PostProcess, Textures, Effects, Foliage, Shading
};

UCLASS()
class OUTBREAKROYALE_API UOutbreakGameUserSettings : public UGameUserSettings
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Outbreak|Settings")
    void ApplyQualityPreset(int32 Preset);

    UFUNCTION(BlueprintCallable, Category="Outbreak|Settings")
    void SetQualityCategory(EOutbreakQualityCategory Category, int32 Quality);

    UFUNCTION(BlueprintCallable, Category="Outbreak|Settings")
    void SetResolutionScale(float Percentage);

    UFUNCTION(BlueprintCallable, Category="Outbreak|Settings")
    void SetFrameLimit(float FPS);

    UFUNCTION(BlueprintCallable, Category="Outbreak|Settings")
    void SetVSync(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category="Outbreak|Settings")
    void ApplyAndSave();
};
