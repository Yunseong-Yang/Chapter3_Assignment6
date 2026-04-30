// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class ASSIGNMENT6_API AMovingPlatform : public AActor
{
	GENERATED_BODY()

public:
	AMovingPlatform();
	
	void SetMoveSpeed(float InSpeed) { MoveSpeed = InSpeed; }
	void SetMaxRange(float InRange) { MaxRange = InRange; }
	void SetMoveDirection(const FVector& InDirection) { MoveDirection = InDirection; }

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void HideActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	FVector MoveDirection;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MoveSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MaxRange;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Movement")
	FVector StartLocation;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Movement")
	float CurrentDistance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timer")
	bool bUseHideActorTimer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timer")
	float Time;

private:
	FTimerHandle HideActorTimerHandle;
	float DirectionSize;
	bool bIsActive;
};


