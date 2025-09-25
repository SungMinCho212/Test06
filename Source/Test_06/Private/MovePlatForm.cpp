// Fill out your copyright notice in the Description page of Project Settings.


#include "MovePlatForm.h"


AMovePlatForm::AMovePlatForm()
{
    PrimaryActorTick.bCanEverTick = true;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);
    Mesh->SetMobility(EComponentMobility::Movable);

}
void AMovePlatForm::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    
    if (!bSnapStartToActorLocationOnBeginPlay)
    {
        SetActorLocation(StartLocation);
    }
}

void AMovePlatForm::BeginPlay()
{
	Super::BeginPlay();
    if (bSnapStartToActorLocationOnBeginPlay)
    {
        StartLocation = GetActorLocation();
    }

    CachedStartLocation = StartLocation;

    const FVector Target = CachedStartLocation + MoveOffset;
    MoveLocation = (Target - CachedStartLocation).GetSafeNormal();

    Directionsign = 1;
    SetActorLocation(CachedStartLocation);
}

// Called every frame
void AMovePlatForm::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    
    if (bLiveRecalculate)
    {
        
        const FVector Target = CachedStartLocation + MoveOffset;
        MoveLocation = (Target - CachedStartLocation).GetSafeNormal();
    }

    const float Range = bUseoffsetAsRange ? MoveOffset.Length() : MaxRange;
    if (Range <= KINDA_SMALL_NUMBER || MoveSpeed <= KINDA_SMALL_NUMBER)
    {
        return;
    }

    
    const FVector Delta = MoveLocation * MoveSpeed * DeltaTime * static_cast<float>(Directionsign);
    const FVector NewLocation = GetActorLocation() + Delta;
    SetActorLocation(NewLocation);

    
    const float Traveled = FVector::Dist(CachedStartLocation, NewLocation);

    
    if (Traveled >= Range)
    {
       
        const float Overshoot = Traveled - Range;
        const FVector Correction = MoveLocation * Overshoot * static_cast<float>(Directionsign);
        SetActorLocation(NewLocation - Correction);

        
        Directionsign *= -1;

        
        CachedStartLocation = GetActorLocation();
    }
}

