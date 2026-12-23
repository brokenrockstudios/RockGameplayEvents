// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#include "CQTest.h"
#include "Misc/MiscHelperFunctions.h"
#include "RockGameplayEventsTestFixture.h"

#if WITH_EDITOR
#include "RockEventsEditorFunctionLibrary.h"
#endif

#if WITH_DEV_AUTOMATION_TESTS

/** What fills the delegate and function dropdowns in the details panel. */
TEST_CLASS(RockGameplayEventsReflection, "BRS.RockGameplayEvents.Reflection")
{
	FRockGameplayEventsFixture Fixture;

	static const FRockDelegateInfo* FindDelegate(const TArray<FRockDelegateInfo>& Infos, const TCHAR* Name)
	{
		return Infos.FindByPredicate([Name](const FRockDelegateInfo& Info) { return Info.Name == Name; });
	}

	TEST_METHOD(Delegates_OfEveryKindAreListedWithTheirType)
	{
		const TArray<FRockDelegateInfo> Infos = UMiscHelperFunctions::GetDelegatesForActorClass(ARockTestTriggerActor::StaticClass());

		const FRockDelegateInfo* Multicast = FindDelegate(Infos, TEXT("OnFired"));
		const FRockDelegateInfo* Sparse = FindDelegate(Infos, TEXT("OnFiredSparse"));
		const FRockDelegateInfo* Single = FindDelegate(Infos, TEXT("OnFiredSingle"));
		ASSERT_THAT(IsNotNull(Multicast));
		ASSERT_THAT(IsNotNull(Sparse));
		ASSERT_THAT(IsNotNull(Single));
		ASSERT_THAT(IsTrue(Multicast->DelegateType == ERockDelegateType::MulticastDelegate));
		ASSERT_THAT(IsTrue(Sparse->DelegateType == ERockDelegateType::MulticastDelegate));
		ASSERT_THAT(IsTrue(Single->DelegateType == ERockDelegateType::BlueprintDelegate));
		ASSERT_THAT(IsNotNull(FindDelegate(Infos, TEXT("OnDestroyed")), TEXT("inherited AActor delegates are listed")));
	}

#if WITH_EDITOR
	TEST_METHOD(CompatibleFunctions_MatchTheDelegateSignature)
	{
		ARockTestReceiverActor& Receiver = Fixture.Spawner.SpawnActor<ARockTestReceiverActor>();
		const TArray<FRockDelegateInfo> Infos = UMiscHelperFunctions::GetDelegatesForActorClass(ARockTestTriggerActor::StaticClass());
		const FRockDelegateInfo* Multicast = FindDelegate(Infos, TEXT("OnFired"));
		ASSERT_THAT(IsNotNull(Multicast));

		TArray<FString> Names;
		for (const FRockFunctionInfo& Info : URockEventsEditorFunctionLibrary::GetCompatibleFunctionsForDelegate(&Receiver, *Multicast))
		{
			Names.Add(Info.Name);
		}

		ASSERT_THAT(IsTrue(Names.Contains(TEXT("Receive"))));
		ASSERT_THAT(IsTrue(Names.Contains(TEXT("ReceiveOther"))));
		ASSERT_THAT(IsFalse(Names.Contains(TEXT("ReceiveNumber"))));
	}
#endif
};

#endif // WITH_DEV_AUTOMATION_TESTS
