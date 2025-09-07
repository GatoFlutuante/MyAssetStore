// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Components/ArrowComponent.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseTurret.generated.h"

UENUM(BlueprintType)
enum class ETurretState : uint8
{
	Inative,
	Idle,
	Tracking
};

UCLASS()
class MYASSETSTORE_API ABaseTurret : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseTurret();

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	class UStaticMeshComponent* TurretMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	class UStaticMeshComponent* BaseMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
    AActor* TargetActor;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	class UArrowComponent* MuzzleLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	ETurretState TurretState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float rotationSpeed = 5.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float turretRange = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float fireRate = 1.0f; // Shots per second

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float fireAngleThreshold = 5.0f; // Degrees

private:
	void SetTurretState(ETurretState NewState);

	float GetDistanceToTarget() const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Turret")
	bool CanTrackTarget() const;

	UFUNCTION(BlueprintCallable, Category = "Turret")
	void StartTracking(AActor* newTarget);
	UFUNCTION(BlueprintCallable, Category = "Turret")
	void StopTracking();

	UFUNCTION(BlueprintCallable, Category = "Turret")
	void StartIdle();

	UFUNCTION(BlueprintCallable, Category = "Turret")
	void StartFiring();
	UFUNCTION(BlueprintCallable, Category = "Turret")
	void StopFiring();
	bool bIsFiring = false;

	UFUNCTION(BlueprintCallable, Category = "Turret")
	virtual void SetupTurretTarget(AActor* newTarget);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Turret")
	bool CanFire() const { return TargetActor != nullptr && GetDistanceToTarget() <= turretRange && GetDistanceRotationToTarget() <= fireAngleThreshold; }

    UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Turret")
    float GetDistanceRotationToTarget() const 
    {
		if (!TargetActor || !TurretMesh)
		{
			return 180.0f; // Valor máximo de diferença de ângulo
		}

		FVector TurretForward = TurretMesh->GetForwardVector();
		FVector ToTarget = (TargetActor->GetActorLocation() - TurretMesh->GetComponentLocation()).GetSafeNormal();

		float DotProduct = FVector::DotProduct(TurretForward, ToTarget);
		DotProduct = FMath::Clamp(DotProduct, -1.0f, 1.0f);

		float AngleRadians = FMath::Acos(DotProduct);
		float AngleDegrees = FMath::RadiansToDegrees(AngleRadians);

		return AngleDegrees;
    }

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Function to rotate the turret to look at a target
	FTimerHandle TrackingTimerHandle;
	FTimerHandle FiringTimerHandle;
	FTimerHandle ResetRotationTimerHandle;

	UFUNCTION(BlueprintCallable, Category = "Turret")
	void RotateTurret(FVector Direction);

	UFUNCTION(BlueprintCallable, Category = "Turret")
	void RotateTurretToTarget(FVector TargetLocation);

	UFUNCTION(BlueprintCallable, Category = "Turret")
	void ResetTurretRotation();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Turret")
	void DispairTurret();
};
