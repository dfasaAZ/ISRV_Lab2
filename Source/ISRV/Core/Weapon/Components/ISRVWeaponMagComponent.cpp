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
	return true;
}

bool UISRVWeaponMagComponent::Reload(int32 AvailableReserveAmmo)
{
	if (!CanReload(AvailableReserveAmmo))
	{
		return false;
	}
    
	int32 NeededAmmo = MagazineCapacity - CurrentAmmo;
	int32 AmmoToTransfer = FMath::Min(NeededAmmo, AvailableReserveAmmo);
    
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