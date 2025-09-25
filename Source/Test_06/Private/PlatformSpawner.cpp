
#include "PlatformSpawner.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "Kismet/KismetMathLibrary.h"

#include "MovePlatForm.h"
#include "RollPlatForm.h"
#include "DisappearingPlatform.h" 

APlatformSpawner::APlatformSpawner()
{
    PrimaryActorTick.bCanEverTick = false;

    SpawnArea = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnArea"));
    SetRootComponent(SpawnArea);
    SpawnArea->SetBoxExtent(FVector(2000.f, 2000.f, 400.f));
}


static TSubclassOf<AActor> PickClassByWeightImpl(const TArray<FSpawnChoice>& Choices, float Rand01)
{
    double total = 0.0;
    for (const auto& c : Choices)
        if (c.Class && c.Weight > 0.f) total += c.Weight;

    if (total <= 0.0) return nullptr;

    double acc = 0.0;
    const double pick = static_cast<double>(Rand01) * total;
    for (const auto& c : Choices)
    {
        if (!c.Class || c.Weight <= 0.f) continue;
        acc += c.Weight;
        if (pick <= acc) return c.Class;
    }
    return nullptr;
}

TSubclassOf<AActor> APlatformSpawner::PickClassByWeight(FRandomStream* Stream) const
{
    if (SpawnChoices.Num() > 0)
    {
        const float r = Stream ? Stream->FRand() : FMath::FRand(); // 0~1
        return PickClassByWeightImpl(SpawnChoices, r);
    }
    // 하위호환: 목록이 없으면 단일 클래스 사용
    return ClassToSpawn;
}

void APlatformSpawner::BeginPlay()
{
    Super::BeginPlay();

    
    if (SpawnChoices.Num() == 0 && !ClassToSpawn) return;

    FRandomStream* OptStream = nullptr;
    FRandomStream Stream;
    if (RandomSeed != 0)
    {
        Stream.Initialize(RandomSeed);
        OptStream = &Stream;
    }

    for (int32 i = 0; i < SpawnCount; ++i)
    {
        TSubclassOf<AActor> ChosenClass = PickClassByWeight(OptStream);
        if (!ChosenClass) continue;

        const FVector Loc = GetRandomPointInBox();
        const FRotator Rot = OptStream
            ? FRotator(0.f, OptStream->FRandRange(0.f, 360.f), 0.f)
            : FRotator::ZeroRotator;

        FActorSpawnParameters Params;
        AActor* Spawned = GetWorld()->SpawnActor<AActor>(ChosenClass, Loc, Rot, Params);
        if (!Spawned) continue;

        // === 타입별 초기값 주입 ===
        if (AMovePlatForm* Move = Cast<AMovePlatForm>(Spawned))
        {
            const float Range = OptStream ? OptStream->FRandRange(RangeMin, RangeMax)
                : FMath::FRandRange(RangeMin, RangeMax);
            Move->MoveSpeed = OptStream ? OptStream->FRandRange(MoveSpeedMin, MoveSpeedMax)
                : FMath::FRandRange(MoveSpeedMin, MoveSpeedMax);
            Move->bUseoffsetAsRange = false;
            Move->MaxRange = Range;

            const FVector RandDir = OptStream ? OptStream->VRand() : FMath::VRand();
            Move->StartLocation = Loc;
            Move->MoveOffset = RandDir.GetSafeNormal() * Range;
        }
        else if (ARollPlatForm* RotPlat = Cast<ARollPlatForm>(Spawned))
        {
            const float P = OptStream ? OptStream->FRandRange(RotSpeedMin.Pitch, RotSpeedMax.Pitch)
                : FMath::FRandRange(RotSpeedMin.Pitch, RotSpeedMax.Pitch);
            const float Y = OptStream ? OptStream->FRandRange(RotSpeedMin.Yaw, RotSpeedMax.Yaw)
                : FMath::FRandRange(RotSpeedMin.Yaw, RotSpeedMax.Yaw);
            const float Rv = OptStream ? OptStream->FRandRange(RotSpeedMin.Roll, RotSpeedMax.Roll)
                : FMath::FRandRange(RotSpeedMin.Roll, RotSpeedMax.Roll);
            RotPlat->RSpeed = FRotator(P, Y, Rv);
        }
        else if (ADisappearingPlatform* Dis = Cast<ADisappearingPlatform>(Spawned))
        {
            
            Dis->SequenceIndex = i;
            Dis->SequenceSpacingSeconds = SequenceSpacingSeconds;

        }
    }
}

FVector APlatformSpawner::GetRandomPointInBox() const
{
    const FVector Extent = SpawnArea->GetScaledBoxExtent();
    return UKismetMathLibrary::RandomPointInBoundingBox(GetActorLocation(), Extent);
}

void APlatformSpawner::ApplyRandomParams(AActor* Spawned) const
{
   
    if (AMovePlatForm* Move = Cast<AMovePlatForm>(Spawned))
    {
        const float Range = FMath::FRandRange(RangeMin, RangeMax);
        Move->MoveSpeed = FMath::FRandRange(MoveSpeedMin, MoveSpeedMax);
        Move->bUseoffsetAsRange = false;
        Move->MaxRange = Range;

        const FVector RandDir = FMath::VRand();
        Move->StartLocation = Spawned->GetActorLocation();
        Move->MoveOffset = RandDir.GetSafeNormal() * Range;
    }
    else if (ARollPlatForm* RotPlat = Cast<ARollPlatForm>(Spawned))
    {
        const float P = FMath::FRandRange(RotSpeedMin.Pitch, RotSpeedMax.Pitch);
        const float Y = FMath::FRandRange(RotSpeedMin.Yaw, RotSpeedMax.Yaw);
        const float Rv = FMath::FRandRange(RotSpeedMin.Roll, RotSpeedMax.Roll);
        RotPlat->RSpeed = FRotator(P, Y, Rv);
    }
}
