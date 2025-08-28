// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	ETurretState TurretState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret")
	float rotationSpeed = 5.0f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Function to rotate the turret to look at a target
	UFUNCTION(BlueprintCallable, Category = "Turret")
	void RotateTurretToTarget(FVector TargetLocation);
};
