#include "World/SpawnPointGenerator.h"
#include "Engine/World.h"
#include "Engine/TargetPoint.h"
#include "World/SpawnPoint.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/Actor.h"

ASpawnPointGenerator::ASpawnPointGenerator()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void ASpawnPointGenerator::BeginPlay()
{
    Super::BeginPlay();

    if (bGenerateOnBeginPlay)
    {
        GeneratePoints();
    }
}

void ASpawnPointGenerator::GeneratePoints()
{
    if (!GetWorld())
    {
        return;
    }

    if (NumPoints <= 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("SpawnPointGenerator: NumPoints <= 0"));
        return;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    for (int32 i = 0; i < NumPoints; ++i)
    {
        float AngleDeg = StartAngleDeg + (360.0f / NumPoints) * i;
        float AngleRad = FMath::DegreesToRadians(AngleDeg);
        FVector Offset;
        Offset.X = FMath::Cos(AngleRad) * Radius;
        Offset.Y = FMath::Sin(AngleRad) * Radius;
        Offset.Z = Height;

        FVector SpawnLocation = GetActorLocation() + Offset;

        if (bSpawnAsTargetPoint)
        {
            ATargetPoint* TP = GetWorld()->SpawnActor<ATargetPoint>(ATargetPoint::StaticClass(), SpawnLocation, FRotator::ZeroRotator, SpawnParams);
            if (TP)
            {
                FString Name = FString::Printf(TEXT("TP_%s_%d"), *GetName(), i);
                TP->Rename(*Name);
            }
        }

        if (bSpawnAsSpawnPoint)
        {
            ASpawnPoint* SP = GetWorld()->SpawnActor<ASpawnPoint>(ASpawnPoint::StaticClass(), SpawnLocation, FRotator::ZeroRotator, SpawnParams);
            if (SP)
            {
                FString Name = FString::Printf(TEXT("SP_%s_%d"), *GetName(), i);
                SP->Rename(*Name);
            }
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("SpawnPointGenerator: Generated %d points around %s"), NumPoints, *GetName());
}
