// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RandomSpawner.generated.h"

class ARotatingPlatform;
class AMovingPlatform;

UCLASS()
class ASSIGNMENT6_API ARandomSpawner : public AActor
{
	GENERATED_BODY()

public:
	ARandomSpawner();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSubclassOf<ARotatingPlatform> RotatingClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSubclassOf<AMovingPlatform> MovingClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int32 RotatingCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int32 MovingCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	FVector SpawnBoxSize;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random")
	FVector RotationRateMin;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random")
	FVector RotationRateMax;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random")
	float MoveSpeedMin;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random")
	float MoveSpeedMax;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random")
	float MaxRangeMin;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random")
	float MaxRangeMax;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random")
	FVector MoveDirectionMin;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random")
	FVector MoveDirectionMax;

private:
	FVector GetRandomPoint() const;
	void SpawnRotating();
	void SpawnMoving();
};


