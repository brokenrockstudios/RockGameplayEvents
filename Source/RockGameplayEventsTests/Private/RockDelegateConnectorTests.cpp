// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#include "CQTest.h"
#include "RockGameplayEventsTestFixture.h"
#include "TimerManager.h"

#if WITH_DEV_AUTOMATION_TESTS

/** The core path: a trigger's delegate, wired by name through URockDelegateConnectorComponent, calls a function on a receiver. */
TEST_CLASS(RockDelegateConnector, "BRS.RockGameplayEvents.Connector")
{
	FRockGameplayEventsFixture Fixture;
	ARockTestTriggerActor* Trigger = nullptr;
	ARockTestReceiverActor* Receiver = nullptr;
	URockDelegateConnectorComponent* Connector = nullptr;

	const FName Fired = GET_MEMBER_NAME_CHECKED(ARockTestTriggerActor, OnFired);
	const FName Receive = GET_FUNCTION_NAME_CHECKED(ARockTestReceiverActor, Receive);
	const FName ReceiveOther = GET_FUNCTION_NAME_CHECKED(ARockTestReceiverActor, ReceiveOther);

	BEFORE_EACH()
	{
		Trigger = &Fixture.Spawner.SpawnActor<ARockTestTriggerActor>();
		Receiver = &Fixture.Spawner.SpawnActor<ARockTestReceiverActor>();
		Connector = &Fixture.AddConnector(*Trigger);
	}

	TEST_METHOD(Multicast_CallsTheBoundFunctionWithTheInstigator)
	{
		Fixture.Connect(*Connector, Fired, Receiver, Receive);
		Trigger->DispatchBeginPlay();

		Trigger->OnFired.Broadcast(Trigger);

		ASSERT_THAT(AreEqual(1, Receiver->ReceiveCount));
		ASSERT_THAT(IsTrue(Receiver->LastInstigator.Get() == Trigger));
		ASSERT_THAT(AreEqual(0, Receiver->OtherCount));
	}

	TEST_METHOD(Multicast_FiresOncePerBroadcast)
	{
		Fixture.Connect(*Connector, Fired, Receiver, Receive);
		Trigger->DispatchBeginPlay();

		Trigger->OnFired.Broadcast(Trigger);
		Trigger->OnFired.Broadcast(nullptr);

		ASSERT_THAT(AreEqual(2, Receiver->ReceiveCount));
		ASSERT_THAT(IsNull(Receiver->LastInstigator.Get()));
	}

	TEST_METHOD(NothingIsBoundBeforeBeginPlay)
	{
		Fixture.Connect(*Connector, Fired, Receiver, Receive);

		ASSERT_THAT(IsFalse(Trigger->OnFired.IsBound()));
	}

	TEST_METHOD(Sparse_CallsTheBoundFunction)
	{
		Fixture.Connect(*Connector, GET_MEMBER_NAME_CHECKED(ARockTestTriggerActor, OnFiredSparse), Receiver, Receive);
		Trigger->DispatchBeginPlay();

		Trigger->OnFiredSparse.Broadcast(Trigger);

		ASSERT_THAT(AreEqual(1, Receiver->ReceiveCount));
		ASSERT_THAT(IsTrue(Receiver->LastInstigator.Get() == Trigger));
	}

	TEST_METHOD(Single_CallsTheBoundFunction)
	{
		Fixture.Connect(*Connector, GET_MEMBER_NAME_CHECKED(ARockTestTriggerActor, OnFiredSingle), Receiver, Receive, ERockDelegateType::BlueprintDelegate);
		Trigger->DispatchBeginPlay();

		ASSERT_THAT(IsTrue(Trigger->OnFiredSingle.ExecuteIfBound(Trigger)));
		ASSERT_THAT(AreEqual(1, Receiver->ReceiveCount));
		ASSERT_THAT(IsTrue(Receiver->LastInstigator.Get() == Trigger));
	}

	TEST_METHOD(OneDelegate_ReachesEveryBinding)
	{
		ARockTestReceiverActor& Second = Fixture.Spawner.SpawnActor<ARockTestReceiverActor>();
		Fixture.Connect(*Connector, Fired, Receiver, Receive);
		Fixture.Connect(*Connector, Fired, Receiver, ReceiveOther);
		FRockGameplayEventBinding ToSecond = Connector->DelegateConnections[0].Bindings[0];
		ToSecond.TargetActor = &Second;
		Connector->DelegateConnections[0].Bindings.Add(ToSecond);
		Trigger->DispatchBeginPlay();

		Trigger->OnFired.Broadcast(Trigger);

		ASSERT_THAT(AreEqual(1, Receiver->ReceiveCount));
		ASSERT_THAT(AreEqual(1, Receiver->OtherCount));
		ASSERT_THAT(AreEqual(1, Second.ReceiveCount));
	}

	TEST_METHOD(BrokenBindings_AreSkippedAndTheRestStillBind)
	{
		Fixture.Connect(*Connector, Fired, nullptr, Receive);
		Fixture.Connect(*Connector, Fired, Receiver, FName("NoSuchFunction"));
		Fixture.Connect(*Connector, Fired, Receiver, NAME_None);
		Fixture.Connect(*Connector, FName("NoSuchDelegate"), Receiver, Receive);
		Fixture.Connect(*Connector, Fired, Receiver, Receive);
		Trigger->DispatchBeginPlay();

		Trigger->OnFired.Broadcast(Trigger);

		ASSERT_THAT(AreEqual(1, Receiver->ReceiveCount));
	}

	TEST_METHOD(DestroyedReceiver_IsNotCalled)
	{
		Fixture.Connect(*Connector, Fired, Receiver, Receive);
		Trigger->DispatchBeginPlay();
		Receiver->Destroy();

		Trigger->OnFired.Broadcast(Trigger);

		ASSERT_THAT(AreEqual(0, Receiver->ReceiveCount));
	}

	/** By default the connector removes itself on the first tick after BeginPlay; what it bound must stay bound. */
	TEST_METHOD(AutoDestroy_RemovesTheConnectorAndKeepsTheBinding)
	{
		Fixture.Connect(*Connector, Fired, Receiver, Receive);
		Trigger->DispatchBeginPlay();

		Fixture.Spawner.GetWorld().GetTimerManager().Tick(0.1f);

		ASSERT_THAT(IsNull(Trigger->FindComponentByClass<URockDelegateConnectorComponent>()));
		Trigger->OnFired.Broadcast(Trigger);
		ASSERT_THAT(AreEqual(1, Receiver->ReceiveCount));
	}

	TEST_METHOD(AutoDestroyOff_KeepsTheConnector)
	{
		Connector->bAutoDestroyAfterBind = false;
		Fixture.Connect(*Connector, Fired, Receiver, Receive);
		Trigger->DispatchBeginPlay();

		Fixture.Spawner.GetWorld().GetTimerManager().Tick(0.1f);

		ASSERT_THAT(IsTrue(Trigger->FindComponentByClass<URockDelegateConnectorComponent>() == Connector));
	}
};

#endif // WITH_DEV_AUTOMATION_TESTS
