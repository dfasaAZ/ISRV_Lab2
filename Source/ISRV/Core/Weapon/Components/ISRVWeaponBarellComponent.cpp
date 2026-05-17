// ISRV 2026. ITMO. Grandilevskii Aleksei

#include "ISRVWeaponBarellComponent.h"

#include <Kismet/GameplayStatics.h>
#include <Components/DecalComponent.h>
#include <GameFramework/DamageType.h>
#include <Engine/DamageEvents.h>

void UISRVWeaponBarellComponent::Shot(
	const FVector& ShotStart,
	const FVector& ShotDirection,
	float SpreadAngle,
	float DamagePercent /* = 1.f */ )
{
	const FVector& MuzzleLocation = GetComponentLocation();
	FVector RealDirection = ShotDirection;

	FVector ShotEnd = ShotStart + FiringRange * RealDirection;

	DrawDebugLine(GetWorld(), ShotStart, ShotEnd, FColor::Purple, false, 2.f, (uint8)0U, 1.f);

	FHitResult HitResult;
	if (GetWorld()->LineTraceSingleByChannel(HitResult, ShotStart, ShotEnd, ECC_Pawn))
	{
		ProcessHit(HitResult, RealDirection);
	}

	// TODO: decals
}

FVector UISRVWeaponBarellComponent::GetBulletSpreadOffset(float Angle, FRotator ShotRotation) const
{
	float SpreadSize = FMath::Tan(Angle);
	float RotationAngle = FMath::RandRange(0.f, 2 * PI);

	float SpreadY = FMath::Cos(RotationAngle);
	float SpreadZ = FMath::Sin(RotationAngle);

	FVector Result = (ShotRotation.RotateVector(FVector::UpVector) * SpreadZ
		+ ShotRotation.RotateVector(FVector::RightVector) * SpreadY) * SpreadSize;

	return Result;
}

void UISRVWeaponBarellComponent::ProcessHit(const FHitResult& HitResult, const FVector& Direction)
{
	AActor* HitActor = HitResult.GetActor();
	if (!IsValid(HitActor)) {
		return;
	}

	FPointDamageEvent DamageEvent;
	DamageEvent.HitInfo = HitResult;
	DamageEvent.ShotDirection = Direction;
	DamageEvent.DamageTypeClass = DamageType;

	HitActor->TakeDamage(Damage, DamageEvent, GetOwningController(), GetOwningCharacter());
}

APawn* UISRVWeaponBarellComponent::GetOwningCharacter() const
{
	APawn* OwningWeapon = Cast<APawn>(GetOwner());
	if (!IsValid(OwningWeapon))
	{
		return nullptr;
	}
	return Cast<APawn>(OwningWeapon->GetOwner());
}

AController* UISRVWeaponBarellComponent::GetOwningController() const
{
	auto* owner = GetOwningCharacter();
	return IsValid(owner) ? owner->GetController() : nullptr; 
}