#include "OutbreakGameUserSettings.h"
#include "Scalability.h"

void UOutbreakGameUserSettings::ApplyQualityPreset(int32 Preset)
{
    const int32 Level = FMath::Clamp(Preset, 0, 3); // 0 Low, 1 Medium, 2 High, 3 Epic
    SetOverallScalabilityLevel(Level);
    SetResolutionScaleValueEx(Level == 0 ? 70.f : Level == 1 ? 85.f : Level == 2 ? 100.f : 100.f);
    ApplyAndSave();
}

void UOutbreakGameUserSettings::SetQualityCategory(EOutbreakQualityCategory Category, int32 Quality)
{
    const int32 Value = FMath::Clamp(Quality, 0, 3);
    Scalability::FQualityLevels Levels = Scalability::GetQualityLevels();
    switch (Category)
    {
        case EOutbreakQualityCategory::ViewDistance: Levels.ViewDistanceQuality = Value; break;
        case EOutbreakQualityCategory::AntiAliasing: Levels.AntiAliasingQuality = Value; break;
        case EOutbreakQualityCategory::Shadows: Levels.ShadowQuality = Value; break;
        case EOutbreakQualityCategory::GlobalIllumination: Levels.GlobalIlluminationQuality = Value; break;
        case EOutbreakQualityCategory::Reflections: Levels.ReflectionQuality = Value; break;
        case EOutbreakQualityCategory::PostProcess: Levels.PostProcessQuality = Value; break;
        case EOutbreakQualityCategory::Textures: Levels.TextureQuality = Value; break;
        case EOutbreakQualityCategory::Effects: Levels.EffectsQuality = Value; break;
        case EOutbreakQualityCategory::Foliage: Levels.FoliageQuality = Value; break;
        case EOutbreakQualityCategory::Shading: Levels.ShadingQuality = Value; break;
    }
    Scalability::SetQualityLevels(Levels);
    ApplyAndSave();
}

void UOutbreakGameUserSettings::SetResolutionScale(float Percentage)
{
    SetResolutionScaleValueEx(FMath::Clamp(Percentage, 50.f, 100.f));
    ApplyAndSave();
}

void UOutbreakGameUserSettings::SetFrameLimit(float FPS)
{
    SetFrameRateLimit(FMath::Clamp(FPS, 30.f, 240.f));
    ApplyAndSave();
}

void UOutbreakGameUserSettings::SetVSync(bool bEnabled)
{
    SetVSyncEnabled(bEnabled);
    ApplyAndSave();
}

void UOutbreakGameUserSettings::ApplyAndSave()
{
    ApplySettings(false);
    SaveSettings();
}
