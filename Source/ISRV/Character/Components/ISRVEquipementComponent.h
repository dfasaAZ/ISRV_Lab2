// ISRV 2026. ITMO. Grandilevskii Aleksei

#pragma once

#include "CoreMinimal.h"

#include <Components/ActorComponent.h>

#include "ISRV.h"

#include "ISRVEquipementComponent.generated.h"

class AISRVWeapon;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ISRV_API UISRVEquipementComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UISRVEquipementComponent();


	void EquipLastWeapon();
	void UnequipCurrentWeapon();

	void EquipNextWeapon();
	void EquipPreviousWeapon();

	FORCEINLINE AISRVWeapon* GetCurrentWeapon() const { return currentWeapon; };
	void ReloadCurrentWeapon();
    
	void AddReserveAmmo(EEquipementSlots Slot, int32 Amount);
    
	int32 GetReserveAmmo(EEquipementSlots Slot) const;
    
	bool ConsumeReserveAmmo(EEquipementSlots Slot, int32 Amount);

protected:
	virtual void BeginPlay() override;

private:
	FORCEINLINE uint8 NextWeaponsArraySlotIndex(uint8 CurrentSlotIndex) const
	{
		return CurrentSlotIndex != WeaponArray.Num() - 1 ? CurrentSlotIndex + 1 : 0;
	};
	FORCEINLINE uint8 PreviousWeaponsArraySlotIndex(uint8 CurrentSlotIndex) const
	{
		return CurrentSlotIndex != 0 ? CurrentSlotIndex - 1 : WeaponArray.Num() - 1;
	};

	void EquipItemInSlot(const EEquipementSlots& Slot);
	void InitializeReserveAmmo();

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loadout")
	TMap<EEquipementSlots, TSubclassOf<class AISRVWeapon>> WeaponLoadout;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Loadout")
	TMap<EEquipementSlots, int32> InitialReserveAmmo;

private:
	AISRVWeapon* currentWeapon = nullptr;

	TArray<AISRVWeapon*, TInlineAllocator<(uint8)EEquipementSlots::MAX>> WeaponArray;
	
	TMap<EEquipementSlots, int32> ReserveAmmoMap;
   

	EEquipementSlots PreviousEquippedSlot = EEquipementSlots::None;
	EEquipementSlots CurrentEquippedSlot = EEquipementSlots::None;

	TWeakObjectPtr<class AISRVCharacter> CachedCharacterPtr;
};
