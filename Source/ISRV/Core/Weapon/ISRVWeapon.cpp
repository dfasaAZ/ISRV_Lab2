// ISRV 2026. ITMO. Grandilevskii Aleksei

#include "ISRVWeapon.h"

#include <Components/SceneComponent.h>
#include <Components/SkeletalMeshComponent.h>
#include <Animation/AnimInstance.h>
#include <Animation/AnimMontage.h>

#include "Core/Weapon/Components/ISRVWeaponBarellComponent.h"
#include "Character/ISRVCharacter.h"


AISRVWeapon::AISRVWeapon()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RoolWeapon"));

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WMesh"));
	WeaponBarrel = CreateDefaultSubobject<UISRVWeaponBarellComponent>(TEXT("WBarrel"));
	WeaponMag = CreateDefaultSubobject<UISRVWeaponMagComponent>(TEXT("WMag"));

	WeaponMesh->SetupAttachment(RootComponent);
	WeaponBarrel->SetupAttachment(WeaponMesh, SocketWeaponMuzzle);
	WeaponMag->SetupAttachment(RootComponent);
}

void AISRVWeapon::MakeShot()
{
	if (!WeaponMag || WeaponMag->NeedsReload())
	{
		UE_LOG(LogTemp, Warning, TEXT("MagComponent: Out of ammo! Cannot fire. Ammo: %d/%d"), WeaponMag->GetCurrentAmmo(), WeaponMag->GetMagazineCapacity());
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("OUT OF AMMO!"));
		return;
	}
	AISRVCharacter* Character = StaticCast<AISRVCharacter*>(GetOwner());

	auto* PlayerController = Character->GetController<APlayerController>();
	if (!IsValid(PlayerController))
	{
		return;
	}
	if (!PlayerController->IsLocalController())
	{
		return;
	}
	if (!IsValid(WeaponBarrel))
	{
		return;
	}

	FVector PlayerViewPoint;
	FRotator PlayerViewRotator;
	PlayerController->GetPlayerViewPoint(PlayerViewPoint, PlayerViewRotator);
	
	WeaponMag->ConsumeAmmo();
	UE_LOG(LogTemp, Verbose, TEXT("Weapon %s: Fired shot. Ammo remaining: %d/%d"), *GetName(), WeaponMag->GetCurrentAmmo(), WeaponMag->GetMagazineCapacity());
	GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("Shot performed"));
	WeaponBarrel->Shot(PlayerViewPoint, PlayerViewRotator.RotateVector(FVector::ForwardVector), 0.f);
}