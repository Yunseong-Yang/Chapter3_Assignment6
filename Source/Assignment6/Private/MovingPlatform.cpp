// Fill out your copyright notice in the Description page of Project Settings.

#include "MovingPlatform.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"

AMovingPlatform::AMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);

	MoveDirection = FVector(1.0f, 0.0f, 0.0f);
	MoveSpeed = 150.0f;
	MaxRange = 300.0f;

	bUseHideActorTimer = false;
	Time = 2.0f;

	DirectionSize = 1.0f;
	CurrentDistance = 0.0f;
	bIsActive = true;
}

void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();

	if (bUseHideActorTimer)
	{
		GetWorld()->GetTimerManager().SetTimer(HideActorTimerHandle, this, &AMovingPlatform::HideActor, Time, true);
	}
}

void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsActive)
	{
		return;
	}

	if (MaxRange <= 0.0f)
	{
		SetActorLocation(StartLocation);
		return;
	}
	
	CurrentDistance += FMath::Abs(MoveSpeed) * DeltaTime * DirectionSize;

	if (FMath::Abs(CurrentDistance) > MaxRange)
	{
		CurrentDistance = FMath::Clamp(CurrentDistance, -MaxRange, MaxRange);
		DirectionSize *= -1.0f;
	}

	SetActorLocation(StartLocation + MoveDirection.GetSafeNormal() * CurrentDistance);
}

void AMovingPlatform::HideActor()
{
	bIsActive = !bIsActive;
	SetActorHiddenInGame(!bIsActive);
	SetActorEnableCollision(bIsActive);
}


