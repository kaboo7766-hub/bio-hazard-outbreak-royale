#include "OutbreakInventoryComponent.h"

UOutbreakInventoryComponent::UOutbreakInventoryComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

int32 UOutbreakInventoryComponent::AddItem(FName ItemId, FText DisplayName, int32 Quantity, int32 MaxStack, float UnitWeight)
{
    if (ItemId.IsNone() || Quantity <= 0 || MaxStack <= 0 || UnitWeight < 0.0f) return 0;
    int32 Remaining = Quantity;
    const float AvailableWeight = FMath::Max(0.0f, MaxWeight - GetCurrentWeight());
    if (UnitWeight > KINDA_SMALL_NUMBER)
        Remaining = FMath::Min(Remaining, FMath::FloorToInt((AvailableWeight + KINDA_SMALL_NUMBER) / UnitWeight));
    if (Remaining <= 0) return 0;

    int32 Added = 0;
    for (FOutbreakInventoryEntry& Entry : Entries)
    {
        if (Entry.ItemId == ItemId && Entry.Quantity < Entry.MaxStack)
        {
            const int32 ToAdd = FMath::Min(Remaining, Entry.MaxStack - Entry.Quantity);
            Entry.Quantity += ToAdd;
            Remaining -= ToAdd;
            Added += ToAdd;
            if (Remaining <= 0) break;
        }
    }

    while (Remaining > 0 && Entries.Num() < MaxSlots)
    {
        FOutbreakInventoryEntry NewEntry;
        NewEntry.ItemId = ItemId;
        NewEntry.DisplayName = DisplayName;
        NewEntry.MaxStack = MaxStack;
        NewEntry.UnitWeight = UnitWeight;
        NewEntry.Quantity = FMath::Min(Remaining, MaxStack);
        Remaining -= NewEntry.Quantity;
        Added += NewEntry.Quantity;
        Entries.Add(NewEntry);
    }

    if (Added > 0) OnInventoryChanged.Broadcast();
    return Added;
}

int32 UOutbreakInventoryComponent::RemoveItem(FName ItemId, int32 Quantity)
{
    if (ItemId.IsNone() || Quantity <= 0) return 0;
    int32 Remaining = Quantity;
    for (int32 Index = Entries.Num() - 1; Index >= 0 && Remaining > 0; --Index)
    {
        FOutbreakInventoryEntry& Entry = Entries[Index];
        if (Entry.ItemId != ItemId) continue;
        const int32 ToRemove = FMath::Min(Remaining, Entry.Quantity);
        Entry.Quantity -= ToRemove;
        Remaining -= ToRemove;
        if (Entry.Quantity <= 0) Entries.RemoveAt(Index);
    }
    const int32 Removed = Quantity - Remaining;
    if (Removed > 0) OnInventoryChanged.Broadcast();
    return Removed;
}

int32 UOutbreakInventoryComponent::GetItemCount(FName ItemId) const
{
    int32 Total = 0;
    for (const FOutbreakInventoryEntry& Entry : Entries)
        if (Entry.ItemId == ItemId) Total += Entry.Quantity;
    return Total;
}

float UOutbreakInventoryComponent::GetCurrentWeight() const
{
    float Total = 0.0f;
    for (const FOutbreakInventoryEntry& Entry : Entries)
        Total += Entry.UnitWeight * Entry.Quantity;
    return Total;
}
