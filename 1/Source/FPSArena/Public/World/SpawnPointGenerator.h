#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpawnPointGenerator.generated.h"

UCLASS()
class FPSARENA_API ASpawnPointGenerator : public AActor
{
    GENERATED_BODY()

public:
    ASpawnPointGenerator();

    /** Number of points to generate */
    UPROPERTY(EditAnywhere, Category = "Generator")
    int32 NumPoints = 5;

    /** Radius around actor location to scatter points (cm) */
    UPROPERTY(EditAnywhere, Category = "Generator")
    float Radius = 800.0f;

    /** Height offset from actor location for spawned points (cm) */
    UPROPERTY(EditAnywhere, Category = "Generator")
    float Height = 150.0f;

    /** Spawn ASpawnPoint actors (registered as bot spawn points) */
    UPROPERTY(EditAnywhere, Category = "Generator")
    bool bSpawnAsSpawnPoint = true;

    /** Spawn ATargetPoint actors (used as patrol waypoints) */
    UPROPERTY(EditAnywhere, Category = "Generator")
    bool bSpawnAsTargetPoint = true;

    /** Start angle in degrees for distribution */
    UPROPERTY(EditAnywhere, Category = "Generator")
    float StartAngleDeg = 0.0f;

    /** When true, BeginPlay will auto-generate points at runtime */
    UPROPERTY(EditAnywhere, Category = "Generator")
    bool bGenerateOnBeginPlay = false;

    /** Generate points — can be called from editor (CallInEditor) */
    UFUNCTION(CallInEditor, Category = "Generator")
    void GeneratePoints();

protected:
    virtual void BeginPlay() override;
};
