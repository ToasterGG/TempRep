#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BotAIController.generated.h"

class ABotCharacter;

/**
 * AI controller for bot characters
 * Manages pathfinding and behavior tree execution
 */
UCLASS()
class FPSARENA_API ABotAIController : public AAIController
{
	GENERATED_BODY()

public:
	ABotAIController();

	// ========== LIFECYCLE ==========

	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	virtual void Tick(float DeltaTime) override;

	// ========== BOT REFERENCE ==========

	/** Possessed bot character */
	UPROPERTY(BlueprintReadOnly, Category = "AI")
	ABotCharacter* ControlledBot;

	/** Move to a world location using navigation/pathfinding */
	UFUNCTION(BlueprintCallable, Category = "AI")
	void MoveToTargetLocation(const FVector& TargetLocation, float AcceptanceRadius = 50.0f);

protected:
	/** Initialization complete */
	bool bInitialized = false;

};
