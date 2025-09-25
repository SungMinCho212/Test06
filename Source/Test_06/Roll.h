#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Roll.generated.h"

UCLASS()
class TEST_06_API ARoll : public AActor
{
	GENERATED_BODY()
	
public:	
	
	ARoll();

protected:
	
	virtual void BeginPlay() override;

public:	
	
	virtual void Tick(float DeltaTime) override;

};
