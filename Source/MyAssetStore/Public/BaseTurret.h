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
	Tracking,
	Firing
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

private:
	void SetTurretState(ETurretState NewState);

	float GetDistanceToTarget() const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Turret")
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
	virtual void SetupTurretTarget(AActor* newTarget);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	FTimerHandle TrackingTimerHandle;
	// Function to rotate the turret to look at a target

	UFUNCTION(BlueprintCallable, Category = "Turret")
	void RotateTurret(FVector Direction);

	UFUNCTION(BlueprintCallable, Category = "Turret")
	void RotateTurretToTarget(FVector TargetLocation);
};
