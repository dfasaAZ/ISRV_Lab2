// ISRV 2026. ITMO. Grandilevskii Aleksei

#include "ISRVEquipementComponent.h"

#include "Core/Weapon/ISRVWeapon.h"
#include "Character/ISRVCharacter.h"

UISRVEquipementComponent::UISRVEquipementComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	//checkf(GetOwner()->IsA<AISRVCharacter>(), TEXT("Owner is not a AISRVCharacter"));
	CachedCharacterPtr = StaticCast<AISRVCharacter*>(GetOwner());
}

void UISRVEquipementComponent::BeginPlay()
{
	Super::BeginPlay();
	InitialReserveAmmo.Add(EEquipementSlots::SideArm, 100);
	InitialReserveAmmo.Add(EEquipementSlots::PrimaryWeapon, 100);
	InitialReserveAmmo.Add(EEquipementSlots::SecondaryWeapon, 100);
	InitialReserveAmmo.Add(EEquipementSlots::Throwable, 100);
	InitializeReserveAmmo();
	if (!CachedCharacterPtr.IsValid())
	{
		return;
	}

	WeaponArray.AddZeroed((uint8)EEquipementSlots::MAX);
	for (const auto& WeaponPair : WeaponLoadout)
	{
		if (!IsValid(WeaponPair.Value))
		{
			continue;
		}

		AISRVWeapon* WeaponPtr = GetWorld()->SpawnActor<AISRVWeapon>(WeaponPair.Value);
		WeaponPtr->AttachToComponent(CachedCharacterPtr->GetMesh(), 
			FAttachmentTransformRules::KeepRelativeTransform,
			WeaponPtr->GetUnequippedSocketName()
		);
		WeaponPtr->SetOwner(CachedCharacterPtr.Get());
		WeaponArray[(uint8)WeaponPair.Key] = WeaponPtr;
	}
}

void UISRVEquipementComponent::EquipLastWeapon()
{
	if (PreviousEquippedSlot == EEquipementSlots::None)
	{
		EquipItemInSlot(EEquipementSlots::PrimaryWeapon);
	}
	else
	{
		EquipItemInSlot(PreviousEquippedSlot);
	}
}

void UISRVEquipementComponent::EquipItemInSlot(const EEquipementSlots& Slot)
{
	UnequipCurrentWeapon();
	auto* tempPtr = WeaponArray[static_cast<uint8>(Slot)];
	if (!IsValid(tempPtr))
	{
		return;
	}
	currentWeapon = tempPtr;

	currentWeapon->AttachToComponent(CachedCharacterPtr->GetMesh(),
		FAttachmentTransformRules::KeepRelativeTransform,
		currentWeapon->GetEquippedSocketName());
	CurrentEquippedSlot = Slot;
}

void UISRVEquipementComponent::UnequipCurrentWeapon()
{
	if (CurrentEquippedSlot == EEquipementSlots::None || !IsValid(currentWeapon))
	{
		return;
	}

	currentWeapon->AttachToComponent(CachedCharacterPtr->GetMesh(),
		FAttachmentTransformRules::KeepRelativeTransform,
		currentWeapon->GetUnequippedSocketName());
	currentWeapon = nullptr;
	PreviousEquippedSlot = CurrentEquippedSlot;
	CurrentEquippedSlot = EEquipementSlots::None;
}

void UISRVEquipementComponent::EquipNextWeapon()
{
	uint8 CurrentSlotIndex = static_cast<uint8>(CurrentEquippedSlot);
	uint8 NextSlotIndex = NextWeaponsArraySlotIndex(CurrentSlotIndex);

	if (CurrentSlotIndex != NextSlotIndex)
	{
		EquipItemInSlot(static_cast<EEquipementSlots>(NextSlotIndex));
	}
}

void UISRVEquipementComponent::EquipPreviousWeapon()
{
	uint8 CurrentSlotIndex = static_cast<uint8>(CurrentEquippedSlot);
	uint8 PrevSlotIndex = PreviousWeaponsArraySlotIndex(CurrentSlotIndex);

	if (CurrentSlotIndex != PrevSlotIndex)
	{
		EquipItemInSlot(static_cast<EEquipementSlots>(PrevSlotIndex));
	}
}

void UISRVEquipementComponent::InitializeReserveAmmo()
{
	for (const auto& AmmoPair : InitialReserveAmmo)
	{
		ReserveAmmoMap.Add(AmmoPair.Key, AmmoPair.Value);
	}
}
void UISRVEquipementComponent::ReloadCurrentWeapon()
{
	UE_LOG(LogTemp, Warning, TEXT("MagComponent: Reload started. Reserve available: %d"), GetReserveAmmo(CurrentEquippedSlot));
	if (!currentWeapon || !currentWeapon->GetMagComponent())
	{
		return;
	}
    
	UISRVWeaponMagComponent* MagComp = currentWeapon->GetMagComponent();
	int32 AvailableReserve = GetReserveAmmo(CurrentEquippedSlot);
    
	if (MagComp->CanReload(AvailableReserve))
	{
		int32 AmmoBeforeReload = MagComp->GetCurrentAmmo();
		bool ReloadSuccess = MagComp->Reload(AvailableReserve);
        
		if (ReloadSuccess)
		{
			int32 AmmoConsumed = MagComp->GetCurrentAmmo() - AmmoBeforeReload;
			ConsumeReserveAmmo(CurrentEquippedSlot, AmmoConsumed);
		}
	}
}

int32 UISRVEquipementComponent::GetReserveAmmo(EEquipementSlots Slot) const
{
	if (const int32* AmmoPtr = ReserveAmmoMap.Find(Slot))
	{
		return *AmmoPtr;
	}
	return 0;
}

bool UISRVEquipementComponent::ConsumeReserveAmmo(EEquipementSlots Slot, int32 Amount)
{
	if (int32* AmmoPtr = ReserveAmmoMap.Find(Slot))
	{
		if (*AmmoPtr >= Amount)
		{
			*AmmoPtr -= Amount;
			return true;
		}
	}
	return false;
}

void UISRVEquipementComponent::AddReserveAmmo(EEquipementSlots Slot, int32 Amount)
{
	int32& CurrentReserve = ReserveAmmoMap.FindOrAdd(Slot, 0);
	CurrentReserve += Amount;
}