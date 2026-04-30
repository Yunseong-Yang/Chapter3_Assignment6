// Fill out your copyright notice in the Description page of Project Settings.

#include "RotatingPlatform.h"
#include "Components/StaticMeshComponent.h"

ARotatingPlatform::ARotatingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	RotationRate = FRotator(0.0f, 90.0f, 0.0f);
}

void ARotatingPlatform::SetRotationRate(const FRotator& InRate)
{
	RotationRate = InRate;
}

FRotator ARotatingPlatform::GetRotationRate() const
{
	return RotationRate;
}

void ARotatingPlatform::BeginPlay()
{
	Super::BeginPlay();
}

void ARotatingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!RotationRate.IsNearlyZero())
	{
		AddActorLocalRotation(RotationRate * DeltaTime);
	}
}


