#include "ISRVWeaponMagComponent.h"

UISRVWeaponMagComponent::UISRVWeaponMagComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UISRVWeaponMagComponent::Initialize(int32 InMagazineCapacity)
{
	MagazineCapacity = InMagazineCapacity;
	CurrentAmmo = MagazineCapacity;
}

bool UISRVWeaponMagComponent::ConsumeAmmo(int32 Amount)
{
	if (CurrentAmmo < Amount)
	{
		return false;
	}
    
	CurrentAmmo -= Amount;
	UE_LOG(LogTemp, Warning, TEXT("MagComponent: Consumed %d ammo. Remaining in mag: %d/%d"),Amount, CurrentAmmo, MagazineCapacity);
	GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, FString::Printf(TEXT("Ammo: %d/%d"), CurrentAmmo, MagazineCapacity));
	return true;
}

bool UISRVWeaponMagComponent::Reload(int32 AvailableReserveAmmo)
{
	if (!CanReload(AvailableReserveAmmo))
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, FString::Printf(TEXT("No spare ammo!")));
		return false;
	}
    
	int32 NeededAmmo = MagazineCapacity - CurrentAmmo;
	int32 AmmoToTransfer = FMath::Min(NeededAmmo, AvailableReserveAmmo);
	GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, FString::Printf(TEXT("Reloading... %d -> %d. Spare ammo: %d"), CurrentAmmo, CurrentAmmo + AmmoToTransfer,AvailableReserveAmmo-AmmoToTransfer));
	CurrentAmmo += AmmoToTransfer;
	return true;
}

bool UISRVWeaponMagComponent::CanReload(int32 AvailableReserveAmmo) const
{
	return !IsFull() && AvailableReserveAmmo > 0;
}

bool UISRVWeaponMagComponent::NeedsReload() const
{
	return CurrentAmmo == 0;
}

bool UISRVWeaponMagComponent::IsFull() const
{
	return CurrentAmmo >= MagazineCapacity;
}