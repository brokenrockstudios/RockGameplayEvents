// Copyright (c) 2025 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#pragma once

#include "CoreMinimal.h"
#include "RockGameplayNode.h"
#include "RockGameplayNode_Delay.generated.h"

UCLASS()
class ROCKGAMEPLAYEVENTS_API ARockGameplayNode_Delay : public ARockGameplayNode
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ARockGameplayNode_Delay(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	UPROPERTY(EditAnywhere, Category = "Rock|Delay", meta=(Units="Seconds"))
	float Delay = 1.0;
	
protected:
	UFUNCTION(BlueprintCallable, Category = "Rock|Delay" )
	void TriggerDelayed(AActor* EventInstigator);

	FTimerHandle TimerHandle;

public:
};
