#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OutbreakInventoryComponent.generated.h"

USTRUCT(BlueprintType)
struct FOutbreakInventoryEntry
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
    FName ItemId = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
    FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory", meta=(ClampMin="1"))
    int32 Quantity = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory", meta=(ClampMin="1"))
    int32 MaxStack = 20;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory", meta=(ClampMin="0.0"))
    float UnitWeight = 0.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOutbreakInventoryChanged);

UCLASS(ClassGroup=(Outbreak), meta=(BlueprintSpawnableComponent))
class OUTBREAKROYALE_API UOutbreakInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOutbreakInventoryComponent();

    UPROPERTY(BlueprintAssignable, Category="Inventory")
    FOutbreakInventoryChanged OnInventoryChanged;

    UFUNCTION(BlueprintCallable, Category="Inventory")
    int32 AddItem(FName ItemId, FText DisplayName, int32 Quantity, int32 MaxStack = 20, float UnitWeight = 0.0f);
    UFUNCTION(BlueprintCallable, Category="Inventory")
    int32 RemoveItem(FName ItemId, int32 Quantity);
    UFUNCTION(BlueprintPure, Category="Inventory")
    int32 GetItemCount(FName ItemId) const;
    UFUNCTION(BlueprintPure, Category="Inventory")
    float GetCurrentWeight() const;
    UFUNCTION(BlueprintPure, Category="Inventory")
    float GetMaxWeight() const { return MaxWeight; }
    UFUNCTION(BlueprintPure, Category="Inventory")
    TArray<FOutbreakInventoryEntry> GetEntries() const { return Entries; }

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory", meta=(ClampMin="1"))
    int32 MaxSlots = 24;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Inventory", meta=(ClampMin="0.1"))
    float MaxWeight = 35.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Inventory")
    TArray<FOutbreakInventoryEntry> Entries;
};
