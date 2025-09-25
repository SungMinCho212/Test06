// Fill out your copyright notice in the Description page of Project Settings.


#include "RollPlatForm.h"

// Sets default values
ARollPlatForm::ARollPlatForm()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(Mesh);
	Mesh->SetMobility(EComponentMobility::Movable);

}

// Called when the game starts or when spawned
void ARollPlatForm::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARollPlatForm::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const FRotator DlataRot = RSpeed * DeltaTime;

	if (bUseLocalRotation)
	{
		AddActorLocalRotation(DlataRot);
	}
	else
	{
		AddActorWorldRotation(DlataRot);
	}

}

