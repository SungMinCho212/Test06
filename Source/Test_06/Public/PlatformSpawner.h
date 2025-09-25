#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlatformSpawner.generated.h"

class UBoxComponent;


USTRUCT(BlueprintType)
struct FSpawnChoice
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<AActor> Class = nullptr;

    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))
    float Weight = 1.0f;
};

UCLASS()
class TEST_06_API APlatformSpawner : public AActor
{
    GENERATED_BODY()

public:
    APlatformSpawner();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UBoxComponent* SpawnArea;

public:
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    TSubclassOf<AActor> ClassToSpawn;

    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    TArray<FSpawnChoice> SpawnChoices;

    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner", meta = (ClampMin = "0"))
    int32 SpawnCount = 6;

    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    int32 RandomSeed = 0;

    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random|Move")
    float MoveSpeedMin = 150.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random|Move")
    float MoveSpeedMax = 400.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random|Move")
    float RangeMin = 400.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random|Move")
    float RangeMax = 1200.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random|Rotate")
    FRotator RotSpeedMin = FRotator(0.f, 45.f, 0.f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Random|Rotate")
    FRotator RotSpeedMax = FRotator(0.f, 180.f, 0.f);

    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner|Sequence", meta = (ClampMin = "0.0"))
    float SequenceSpacingSeconds = 0.25f;

private:
    FVector GetRandomPointInBox() const;
    void ApplyRandomParams(AActor* Spawned) const;

    
    TSubclassOf<AActor> PickClassByWeight(struct FRandomStream* Stream) const;
};
