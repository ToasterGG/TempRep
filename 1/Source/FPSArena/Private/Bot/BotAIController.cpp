#include "Bot/BotAIController.h"
#include "Bot/BotCharacter.h"

ABotAIController::ABotAIController()
{
	PrimaryActorTick.TickInterval = 0.0f;
	bStartAILogicOnPossess = true;
}

void ABotAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	ControlledBot = Cast<ABotCharacter>(InPawn);

	if (ControlledBot)
	{
		bInitialized = true;
		UE_LOG(LogTemp, Warning, TEXT("BotAIController possessed %s"), *ControlledBot->BotName);
		// If the bot has a BehaviorTree asset assigned, run it
		if (ControlledBot->BehaviorTree)
		{
			RunBehaviorTree(ControlledBot->BehaviorTree);
			UE_LOG(LogTemp, Warning, TEXT("BotAIController started BehaviorTree for %s"), *ControlledBot->BotName);
		}
	}
}

void ABotAIController::OnUnPossess()
{
	ControlledBot = nullptr;
	Super::OnUnPossess();
}

void ABotAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// AI logic is handled in ABotCharacter::Tick for now
	// This controller is mainly for pathfinding and navigation setup
}

void ABotAIController::MoveToTargetLocation(const FVector& TargetLocation, float AcceptanceRadius)
{
	if (!ControlledBot)
	{
		return;
	}

	FAIMoveRequest MoveReq;
	MoveReq.SetGoalLocation(TargetLocation);
	MoveReq.SetAcceptanceRadius(AcceptanceRadius);
	MoveReq.SetAllowPartialPath(true);
	MoveReq.SetCanStrafe(true);

	FNavPathSharedPtr NavPath;
	MoveTo(MoveReq, &NavPath);
}
