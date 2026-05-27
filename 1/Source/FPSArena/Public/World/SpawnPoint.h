#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnPoint.generated.h"

UCLASS()
class FPSARENA_API ASpawnPoint : public AActor
{
    GENERATED_BODY()

public:
    ASpawnPoint();

    virtual void BeginPlay() override;

    // Optional editor-facing label
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawn")
    FName SpawnLabel = NAME_None;
};
