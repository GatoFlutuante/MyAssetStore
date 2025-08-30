// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/ArrowComponent.h"
#include "Components/StaticMeshComponent.h"
#include "BaseTurret.h"

// Sets default values
ABaseTurret::ABaseTurret()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMesh"));
	TurretMesh->SetupAttachment(RootComponent);
	TurretMesh->SetCollisionProfileName(TEXT("BlockAll"));
	TurretMesh->SetGenerateOverlapEvents(false);
	MuzzleLocation = CreateDefaultSubobject<UArrowComponent>(TEXT("MuzzleLocation"));
	MuzzleLocation->SetupAttachment(TurretMesh);
	TurretState = ETurretState::Idle;
}

// Called when the game starts or when spawned
void ABaseTurret::BeginPlay()
{
	Super::BeginPlay();
	
}

bool ABaseTurret::CanTrackTarget() const
{
	if (!TargetActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("Can't track, target is null"));
		return false;
	}
	if (GetDistanceToTarget() > turretRange)
	{
		UE_LOG(LogTemp, Warning, TEXT("Target out of range"));
		return false;
	}
	return true;
}

float ABaseTurret::GetDistanceToTarget() const
{
	if (!TargetActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("No target actor to calculate distance"));
		return FLT_MAX;
	}

	return FVector::Dist(TargetActor->GetActorLocation(), GetActorLocation());
}

void ABaseTurret::SetTurretState(ETurretState NewState)
{
	TurretState = NewState;
    UE_LOG(LogTemp, Warning, TEXT("Turret State changed to: %d"), (uint8)TurretState);
}

void ABaseTurret::StartTracking(AActor* newTarget)
{
	if (!newTarget)
		return;
	if (TurretState == ETurretState::Tracking)
		return;

	SetTurretState(ETurretState::Tracking);
	TargetActor = newTarget;

	// Inicia "corrotina" (executa TrackTarget a cada 0.02s)
	GetWorld()->GetTimerManager().SetTimer(TrackingTimerHandle, [this]()
		{
			RotateTurretToTarget(TargetActor->GetActorLocation());
		}, 0.02f, true);
}

void ABaseTurret::StopTracking()
{
	GetWorld()->GetTimerManager().ClearTimer(TrackingTimerHandle);
	SetTurretState(ETurretState::Idle);
	RotateTurret(GetActorForwardVector());
	TargetActor = nullptr;
}

void ABaseTurret::StartIdle()
{
	SetTurretState(ETurretState::Idle);
}

void ABaseTurret::StartFiring()
{
	SetTurretState(ETurretState::Firing);
}

void ABaseTurret::SetupTurretTarget(AActor* newTarget)
{
	TargetActor = newTarget;
}
// Called every frame
void ABaseTurret::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABaseTurret::RotateTurretToTarget(FVector TargetLocation)
{
	if (!CanTrackTarget()) {
		StopTracking();
		return;
	}

	RotateTurret(TargetLocation);
}
void ABaseTurret::RotateTurret(FVector Direction)
{
	FVector TurretLocation = TurretMesh->GetComponentLocation();
	FVector d = (Direction - TurretLocation).GetSafeNormal();
	FRotator TargetRotation = d.Rotation();
	FRotator CurrentRotation = TurretMesh->GetComponentRotation();
	FRotator NewRotation = FMath::RInterpTo(CurrentRotation, TargetRotation, GetWorld()->GetDeltaSeconds(), rotationSpeed);
	TurretMesh->SetWorldRotation(NewRotation);
}

