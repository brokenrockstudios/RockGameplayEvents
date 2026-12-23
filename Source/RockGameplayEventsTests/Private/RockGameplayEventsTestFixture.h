// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#pragma once

#include "Component/RockDelegateConnectorComponent.h"
#include "Components/ActorTestSpawner.h"
#include "Engine/World.h"
#include "RockGameplayEventsTestTypes.h"

/**
 * A transient game world plus helpers to wire two actors the way the details panel does.
 *
 * Declare it as a TEST_CLASS member: nothing here touches the engine in a constructor. The world never begins play and never
 * ticks, so call DispatchBeginPlay() on the trigger to make its connector bind.
 */
class FRockGameplayEventsFixture
{
public:
	FActorTestSpawner Spawner;

	URockDelegateConnectorComponent& AddConnector(AActor& Owner)
	{
		URockDelegateConnectorComponent* Connector = NewObject<URockDelegateConnectorComponent>(&Owner);
		Connector->RegisterComponent();
		Owner.AddInstanceComponent(Connector);
		return *Connector;
	}

	static void Connect(URockDelegateConnectorComponent& Connector, FName DelegateName, AActor* Target, FName FunctionName,
		ERockDelegateType Type = ERockDelegateType::MulticastDelegate)
	{
		FRockGameplayEventBinding Binding;
		Binding.TargetActor = Target;
		Binding.FunctionNameToBind = FunctionName;

		FRockGameplayEventConnection& Connection = Connector.DelegateConnections.AddDefaulted_GetRef();
		Connection.DelegatePropertyName = DelegateName;
		Connection.DelegateType = Type;
		Connection.Bindings.Add(Binding);
	}
};
