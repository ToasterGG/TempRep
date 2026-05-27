#include "World/SpawnPoint.h"
#include "Game/FPSArenaGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ASpawnPoint::ASpawnPoint()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void ASpawnPoint::BeginPlay()
{
    Super::BeginPlay();

    AFPSArenaGameMode* GM = Cast<AFPSArenaGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
    if (GM)
    {
        GM->RegisterSpawnPoint(this);
    }
}
