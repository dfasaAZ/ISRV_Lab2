// ISRV 2026. ITMO. Grandilevskii Aleksei

#pragma once

#include "CoreMinimal.h"

#include <GameFramework/Actor.h>

#include "ISRV.h"
#include "Components/ISRVWeaponMagComponent.h"

#include "ISRVWeapon.generated.h"

class UAnimMontage;

UCLASS(BlueprintType)
class ISRV_API AISRVWeapon : public AActor
{
	GENERATED_BODY()

	AISRVWeapon();

#pragma region WEAPON_PROPERTIES
	public:
	FORCEINLINE UISRVWeaponMagComponent* GetMagComponent() const { return WeaponMag; }
	
protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TWeakObjectPtr<UAnimMontage> ReloadMontage;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly)
	TWeakObjectPtr<UAnimMontage> FireMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class USkeletalMeshComponent* WeaponMesh; 

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UISRVWeaponBarellComponent* WeaponBarrel;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UISRVWeaponMagComponent* WeaponMag;
private:
	uint32 CurrentAmmon = 0;

	bool bIsReloading = false;
	bool bIsFiring = false;

	FTimerHandle ReloadTimer;
#pragma endregion

#pragma region WEAPON_ACTIONS
public:
	void MakeShot();
#pragma endregion

#pragma region BASE_EQUIPABLE_INTERFACE
public:
	FORCEINLINE EWeaponType GetEquipableItemType() const { return WeaponType; };
	FORCEINLINE FName GetUnequippedSocketName() const { return UnequippedSocketName; };
	FORCEINLINE FName GetEquippedSocketName() const { return EquippedSocketName; };

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	EWeaponType WeaponType = EWeaponType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName UnequippedSocketName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FName EquippedSocketName;
#pragma endregion

};