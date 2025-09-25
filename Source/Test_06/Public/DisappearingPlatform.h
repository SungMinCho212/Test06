// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DisappearingPlatform.generated.h"

UCLASS()
class TEST_06_API ADisappearingPlatform : public AActor
{
    GENERATED_BODY()

public:
    ADisappearingPlatform();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* Mesh;

    FTimerHandle ToggleTimerHandle;

    void ToggleVisibilityAndCollision();

public:
    // 보이는 시간(초)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Timer", meta = (ClampMin = "0.1"))
    float VisibleTime = 2.0f;

    // 숨김 시간(초)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Timer", meta = (ClampMin = "0.1"))
    float HiddenTime = 1.5f;

    // 시작 상태: 보이는 상태로 시작할지 여부
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Timer")
    bool bStartVisible = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Timer|Sequence", meta = (ClampMin = "0"))
    int32 SequenceIndex = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Platform|Timer|Sequence", meta = (ClampMin = "0.0"))
    float SequenceSpacingSeconds = 0.25f;

private:
    bool bCurrentlyVisible = true;
};
