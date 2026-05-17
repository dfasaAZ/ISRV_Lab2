// ISRV 2026. ITMO. Grandilevskii Aleksei

#pragma once

#include "CoreMinimal.h"

#include <Components/SceneComponent.h>
#include <Materials/MaterialInterface.h>

#include "ISRVWeaponBarellComponent.generated.h"

UCLASS(meta = (BlueprintSpawnableComponent))
class ISRV_API UISRVWeaponBarellComponent : public USceneComponent
{
	GENERATED_BODY()

public: 
	void Shot(
	const FVector& ShotStart, 
	const FVector& ShotDirection, 
	float SpreadAngle, 
	float DamagePercent = 1.f);

protected:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, meta=(ClampMin=0.f, UIMin=0.f))
	float Damage = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Barell attributes")
	float FiringRange = 5000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Barell attributes")
	TSubclassOf<class UDamageType> DamageType;

private:
	FVector GetBulletSpreadOffset(float Angle, FRotator ShotRotation) const;

	void ProcessHit(const FHitResult& HitResult, const FVector& Direction);

	APawn* GetOwningCharacter() const;
	AController* GetOwningController() const;
};