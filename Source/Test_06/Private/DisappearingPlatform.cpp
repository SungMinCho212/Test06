// Fill out your copyright notice in the Description page of Project Settings.


#include "DisappearingPlatform.h"

// Sets default values
ADisappearingPlatform::ADisappearingPlatform()
{
    PrimaryActorTick.bCanEverTick = false;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);
    Mesh->SetMobility(EComponentMobility::Movable);
}

void ADisappearingPlatform::BeginPlay()
{
    Super::BeginPlay();

    bCurrentlyVisible = bStartVisible;
    Mesh->SetVisibility(bCurrentlyVisible, true);
    Mesh->SetCollisionEnabled(bCurrentlyVisible ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);

    const float firstBase = bCurrentlyVisible ? VisibleTime : HiddenTime;
    const float firstOffset = SequenceIndex * SequenceSpacingSeconds; 
    const float firstDelay = FMath::Max(0.f, firstBase + firstOffset);

    GetWorld()->GetTimerManager().SetTimer(
        ToggleTimerHandle, this,
        &ADisappearingPlatform::ToggleVisibilityAndCollision,
        firstDelay, false
    );
}

void ADisappearingPlatform::ToggleVisibilityAndCollision()
{
    bCurrentlyVisible = !bCurrentlyVisible;

    Mesh->SetVisibility(bCurrentlyVisible, true);
    Mesh->SetCollisionEnabled(bCurrentlyVisible ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);

    const float Next = bCurrentlyVisible ? VisibleTime : HiddenTime;
    GetWorld()->GetTimerManager().SetTimer(ToggleTimerHandle, this, &ADisappearingPlatform::ToggleVisibilityAndCollision, Next, false);
}