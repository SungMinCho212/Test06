// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RollPlatForm.generated.h"

UCLASS()
class TEST_06_API ARollPlatForm : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARollPlatForm();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform\Rotation")
	FRotator RSpeed = FRotator(0, 90, 0);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform\Rotation")
	bool bUseLocalRotation = true;


private:
	
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* Mesh;

};
