// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#pragma once

#include "Delegate/RockGameplayEventBinding.h"
#include "GameFramework/Actor.h"

#include "RockGameplayEventsTestTypes.generated.h"

class ARockTestTriggerActor;

DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FRockTestSparseEvent, ARockTestTriggerActor, OnFiredSparse, const AActor*, EventInstigator);
DECLARE_DYNAMIC_DELEGATE_OneParam(FRockTestSingleEvent, const AActor*, EventInstigator);

/** An actor with one delegate of each kind the connector supports. It knows nothing about the plugin's component. */
UCLASS(NotPlaceable, NotBlueprintable, Transient)
class ARockTestTriggerActor : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Test")
	FRockGameplayEvent OnFired;

	UPROPERTY(BlueprintAssignable, Category = "Test")
	FRockTestSparseEvent OnFiredSparse;

	UPROPERTY()
	FRockTestSingleEvent OnFiredSingle;
};

/** An actor with functions to bind to. Records what reached it. */
UCLASS(NotPlaceable, NotBlueprintable, Transient)
class ARockTestReceiverActor : public AActor
{
	GENERATED_BODY()

public:
	int32 ReceiveCount = 0;
	int32 OtherCount = 0;
	TWeakObjectPtr<const AActor> LastInstigator;

	UFUNCTION()
	void Receive(const AActor* EventInstigator)
	{
		++ReceiveCount;
		LastInstigator = EventInstigator;
	}

	UFUNCTION()
	void ReceiveOther(const AActor* EventInstigator)
	{
		++OtherCount;
	}

	/** Does not match FRockGameplayEvent. */
	UFUNCTION()
	void ReceiveNumber(int32 Number)
	{
	}
};
