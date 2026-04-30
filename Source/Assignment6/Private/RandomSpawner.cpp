// Fill out your copyright notice in the Description page of Project Settings.

#include "RandomSpawner.h"
#include "MovingPlatform.h"
#include "RotatingPlatform.h"
#include "Engine/World.h"

ARandomSpawner::ARandomSpawner()
{
	PrimaryActorTick.bCanEverTick = false;

	RotatingCount = 4;
	MovingCount = 4;
	SpawnBoxSize = FVector(800.0f, 800.0f, 200.0f);

	RotationRateMin = FVector(0.0f, 60.0f, 0.0f);
	RotationRateMax = FVector(0.0f, 180.0f, 0.0f);

	MoveSpeedMin = 120.0f;
	MoveSpeedMax = 300.0f;
	MaxRangeMin = 200.0f;
	MaxRangeMax = 500.0f;
	MoveDirectionMin = FVector(-1.0f, -1.0f, 0.0f);
	MoveDirectionMax = FVector(1.0f, 1.0f, 0.0f);
}

void ARandomSpawner::BeginPlay()
{
	Super::BeginPlay();

	for (int32 i = 0; i < RotatingCount; ++i)
	{
		SpawnRotating();
	}

	for (int32 i = 0; i < MovingCount; ++i)
	{
		SpawnMoving();
	}
}

FVector ARandomSpawner::GetRandomPoint() const
{
	return GetActorLocation() + FVector(
		FMath::RandRange(-SpawnBoxSize.X, SpawnBoxSize.X),
		FMath::RandRange(-SpawnBoxSize.Y, SpawnBoxSize.Y),
		FMath::RandRange(-SpawnBoxSize.Z, SpawnBoxSize.Z));
}

void ARandomSpawner::SpawnRotating()
{
	if (!RotatingClass)
	{
		return;
	}

	const FVector SpawnLocation = GetRandomPoint();
	const FRotator SpawnRotation(0.0f, FMath::RandRange(0.0f, 360.0f), 0.0f);
	FActorSpawnParameters Params;

	ARotatingPlatform* Spawned = GetWorld()->SpawnActor<ARotatingPlatform>(RotatingClass, SpawnLocation, SpawnRotation, Params);
	if (!Spawned)
	{
		return;
	}

	const float Pitch = FMath::RandRange(RotationRateMin.X, RotationRateMax.X);
	const float Yaw = FMath::RandRange(RotationRateMin.Y, RotationRateMax.Y);
	const float Roll = FMath::RandRange(RotationRateMin.Z, RotationRateMax.Z);
	Spawned->SetActorRotation(SpawnRotation);
	Spawned->SetActorScale3D(FVector(1.0f));
	Spawned->SetActorEnableCollision(true);
	Spawned->SetRotationRate(FRotator(Pitch, Yaw, Roll));
}

void ARandomSpawner::SpawnMoving()
{
	if (!MovingClass)
	{
		return;
	}

	const FVector SpawnLocation = GetRandomPoint();
	const FRotator SpawnRotation(0.0f, FMath::RandRange(0.0f, 360.0f), 0.0f);

	AMovingPlatform* Spawned = GetWorld()->SpawnActor<AMovingPlatform>(MovingClass, SpawnLocation, SpawnRotation);
	if (!Spawned)
	{
		return;
	}

	const float Speed = FMath::RandRange(MoveSpeedMin, MoveSpeedMax);
	const float Range = FMath::RandRange(MaxRangeMin, MaxRangeMax);
	const FVector Direction = FVector(
		FMath::RandRange(MoveDirectionMin.X, MoveDirectionMax.X),
		FMath::RandRange(MoveDirectionMin.Y, MoveDirectionMax.Y),
		FMath::RandRange(MoveDirectionMin.Z, MoveDirectionMax.Z));

	Spawned->SetMoveSpeed(Speed);
	Spawned->SetMaxRange(Range);
	Spawned->SetMoveDirection(Direction);
}



