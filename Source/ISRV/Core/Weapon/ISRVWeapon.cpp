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
	if (!WeaponMag || !WeaponMag->ConsumeAmmo())
	{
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

	WeaponBarrel->Shot(PlayerViewPoint, PlayerViewRotator.RotateVector(FVector::ForwardVector), 0.f);
}