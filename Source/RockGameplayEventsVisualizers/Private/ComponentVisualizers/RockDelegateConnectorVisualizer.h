// Copyright (c) 2025 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#pragma once

#include "ComponentVisualizer.h"
#include "CoreMinimal.h"
#include "CoreMinimal.h"

class FPrimitiveDrawInterface;
class FSceneView;
class UActorComponent;

struct ROCKGAMEPLAYEVENTSVISUALIZERS_API FRockDelegateConnectorVisualizer: public FComponentVisualizer
{
public:
	// ~Begin FComponentVisualizer Interface
	virtual void DrawVisualization(const UActorComponent* Component, const FSceneView* View, FPrimitiveDrawInterface* PDI) override;
	// ~End FComponentVisualizer Interface
};


