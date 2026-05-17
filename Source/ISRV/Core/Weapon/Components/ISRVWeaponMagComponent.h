#pragma once

#include "ISRVWeaponMagComponent.generated.h"
UCLASS(meta=(BlueprintSpawnableComponent))
class UISRVWeaponMagComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UISRVWeaponMagComponent();

	void Initialize(int32 InMagazineCapacity);
    
	bool ConsumeAmmo(int32 Amount = 1);
    
	bool Reload(int32 AvailableReserveAmmo);
    
	bool CanReload(int32 AvailableReserveAmmo) const;
    
	bool NeedsReload() const;
    
	bool IsFull() const;
    
	FORCEINLINE int32 GetCurrentAmmo() const { return CurrentAmmo; }
    
	FORCEINLINE int32 GetMagazineCapacity() const { return MagazineCapacity; }
    
	FORCEINLINE int32 GetSpaceInMag() const { return MagazineCapacity - CurrentAmmo; }

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ammunition")
	int32 MagazineCapacity = 30;

	UPROPERTY(BlueprintReadOnly, Category = "Ammunition")
	int32 CurrentAmmo = 0;
};