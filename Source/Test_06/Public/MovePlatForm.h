// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovePlatForm.generated.h"

UCLASS()
class TEST_06_API AMovePlatForm : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovePlatForm();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* Mesh;

	FVector CachedStartLocation;
	FVector MoveLocation;
	int32 Directionsign = 1;




public:	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform\Move", meta = (MakeEditWidget =true))
	FVector StartLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform\Move")
	FVector MoveOffset = FVector(800, 0, 0);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform\Move", meta = (ClampMin ="0.0"))
	float MoveSpeed = 200;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform\Move")
	bool bUseoffsetAsRange = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform\Move", meta = (ClampMin = "0.0", EditCondition = "!bUserOffsetAsRange",EditConditionHides))
	float MaxRange =800;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Move")
	bool bSnapStartToActorLocationOnBeginPlay = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Move")
	bool bLiveRecalculate = true;





	

};
