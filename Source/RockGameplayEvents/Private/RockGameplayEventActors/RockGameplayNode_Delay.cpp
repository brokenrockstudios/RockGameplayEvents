// Copyright (c) 2025 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#include "RockGameplayEventActors/RockGameplayNode_Delay.h"

#include "TimerManager.h"
#include "Components/BillboardComponent.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "UObject/ConstructorHelpers.h"


ARockGameplayNode_Delay::ARockGameplayNode_Delay(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;
#if WITH_EDITORONLY_DATA
	struct FConstructorStatics
	{
		ConstructorHelpers::FObjectFinderOptional<UTexture2D> SpriteTextureObject;

		FConstructorStatics(): SpriteTextureObject(TEXT("/RockGameplayEvents/Bubble_Delay"))
		{
		}
	};
	static FConstructorStatics ConstructorStatics;
	if (EditorOnly_Sprite) // null in a commandlet (cook) and on a dedicated server
	{
		EditorOnly_Sprite->Sprite = ConstructorStatics.SpriteTextureObject.Get();
	}
#endif
}

void ARockGameplayNode_Delay::TriggerDelayed(AActor* EventInstigator)
{
	// If the timer already exists, reset it
	if (TimerHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
	}

	FTimerDelegate RespawnDelegate = FTimerDelegate::CreateUObject(this, &ARockGameplayNode_Delay::TriggerOutput, EventInstigator);
	GetWorldTimerManager().SetTimer(TimerHandle, RespawnDelegate, Delay, false);
}
