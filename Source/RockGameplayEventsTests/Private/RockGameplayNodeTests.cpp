// Copyright (c) 2026 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.

#include "CQTest.h"
#include "EngineUtils.h"
#include "RockGameplayEventsTestFixture.h"
#include "RockGameplayEventActors/RockGameplayNode_Compare.h"
#include "RockGameplayEventActors/RockGameplayNode_Debounce.h"
#include "RockGameplayEventActors/RockGameplayNode_Delay.h"
#include "RockGameplayEventActors/RockGameplayNode_FixedData.h"
#include "RockGameplayEventActors/RockGameplayNode_FX.h"
#include "RockGameplayEventActors/RockGameplayNode_LogicGate.h"
#include "RockGameplayEventActors/RockGameplayNode_Random.h"
#include "RockGameplayEventActors/RockGameplayNode_Spawn.h"

#if WITH_DEV_AUTOMATION_TESTS

TEST_CLASS(RockGameplayNodes, "BRS.RockGameplayEvents.Nodes")
{
	FRockGameplayEventsFixture Fixture;

	/** Trigger -> gate -> receiver, wired only through connectors. A node brings its own connector. */
	TEST_METHOD(LogicGate_PassesAnEventOnFromTriggerToReceiver)
	{
		ARockTestTriggerActor& Trigger = Fixture.Spawner.SpawnActor<ARockTestTriggerActor>();
		ARockTestReceiverActor& Receiver = Fixture.Spawner.SpawnActor<ARockTestReceiverActor>();
		ARockGameplayNode_LogicGate& Gate = Fixture.Spawner.SpawnActor<ARockGameplayNode_LogicGate>();
		Gate.GateType = ERockLogicGateType::OR;
		Fixture.Connect(Fixture.AddConnector(Trigger), GET_MEMBER_NAME_CHECKED(ARockTestTriggerActor, OnFired),
			&Gate, GET_FUNCTION_NAME_CHECKED(ARockGameplayNode_LogicGate, InputA_On));
		Fixture.Connect(*Gate.GameplayConnector, GET_MEMBER_NAME_CHECKED(ARockGameplayNode, OnTriggered),
			&Receiver, GET_FUNCTION_NAME_CHECKED(ARockTestReceiverActor, Receive));
		Trigger.DispatchBeginPlay();
		Gate.DispatchBeginPlay();

		Trigger.OnFired.Broadcast(&Trigger);
		ASSERT_THAT(AreEqual(1, Receiver.ReceiveCount));
		ASSERT_THAT(IsTrue(Receiver.LastInstigator.Get() == &Trigger));

		Gate.Disable(nullptr);
		Trigger.OnFired.Broadcast(&Trigger);
		ASSERT_THAT(AreEqual(1, Receiver.ReceiveCount));
	}

	/** An engine delegate on a plain actor drives a node, wired the way a user would in the details panel. */
	TEST_METHOD(Spawn_RunsWhenAPlainActorIsDestroyed)
	{
		AActor& Plain = Fixture.Spawner.SpawnActor<AActor>();
		ARockGameplayNode_Spawn& Spawn = Fixture.Spawner.SpawnActor<ARockGameplayNode_Spawn>();
		Spawn.ActorToSpawn = ARockTestReceiverActor::StaticClass();
		Fixture.Connect(Fixture.AddConnector(Plain), GET_MEMBER_NAME_CHECKED(AActor, OnDestroyed),
			&Spawn, GET_FUNCTION_NAME_CHECKED(ARockGameplayNode_Spawn, TriggerInput));
		Plain.DispatchBeginPlay();
		ASSERT_THAT(IsFalse(static_cast<bool>(TActorIterator<ARockTestReceiverActor>(&Fixture.Spawner.GetWorld()))));

		Plain.Destroy();

		ASSERT_THAT(IsTrue(static_cast<bool>(TActorIterator<ARockTestReceiverActor>(&Fixture.Spawner.GetWorld()))));
	}

	TEST_METHOD(LogicGate_TruthTable)
	{
		struct FRow
		{
			ERockLogicGateType Type;
			bool Expected[4]; // A,B = 00, 01, 10, 11
		};
		const FRow Rows[] = {
			{ERockLogicGateType::AND, {false, false, false, true}},
			{ERockLogicGateType::OR, {false, true, true, true}},
			{ERockLogicGateType::XOR, {false, true, true, false}},
			{ERockLogicGateType::NOT, {true, true, false, false}},
			{ERockLogicGateType::NAND, {true, true, true, false}},
			{ERockLogicGateType::NOR, {true, false, false, false}},
			{ERockLogicGateType::XNOR, {true, false, false, true}},
		};
		ARockGameplayNode_LogicGate& Gate = Fixture.Spawner.SpawnActor<ARockGameplayNode_LogicGate>();
		ARockTestReceiverActor& Receiver = Fixture.Spawner.SpawnActor<ARockTestReceiverActor>();
		FScriptDelegate OnTrue;
		OnTrue.BindUFunction(&Receiver, GET_FUNCTION_NAME_CHECKED(ARockTestReceiverActor, Receive));
		Gate.OnTrueOutput.Add(OnTrue);
		FScriptDelegate OnFalse;
		OnFalse.BindUFunction(&Receiver, GET_FUNCTION_NAME_CHECKED(ARockTestReceiverActor, ReceiveOther));
		Gate.OnFalseOutput.Add(OnFalse);

		for (const FRow& Row : Rows)
		{
			Gate.GateType = Row.Type;
			for (int32 Inputs = 0; Inputs < 4; ++Inputs)
			{
				Gate.InputA(nullptr, (Inputs & 2) != 0);
				Receiver.ReceiveCount = 0;
				Receiver.OtherCount = 0;
				Gate.InputB(nullptr, (Inputs & 1) != 0);

				const FString What = FString::Printf(TEXT("%s, inputs %d"), *UEnum::GetValueAsString(Row.Type), Inputs);
				ASSERT_THAT(AreEqual(Row.Expected[Inputs] ? 1 : 0, Receiver.ReceiveCount, *What));
				ASSERT_THAT(AreEqual(Row.Expected[Inputs] ? 0 : 1, Receiver.OtherCount, *What));
			}
		}
	}

	/** The base class creates no editor sprite in a commandlet, and the subclass constructors used to write to it anyway: a crash in every cook. */
	TEST_METHOD(EveryNode_CanBeConstructedInACommandlet)
	{
		UClass* const Classes[] = {
			ARockGameplayNode_Compare::StaticClass(), ARockGameplayNode_Debounce::StaticClass(), ARockGameplayNode_Delay::StaticClass(),
			ARockGameplayNode_FixedData::StaticClass(), ARockGameplayNode_FX::StaticClass(), ARockGameplayNode_LogicGate::StaticClass(),
			ARockGameplayNode_Random::StaticClass(), ARockGameplayNode_Spawn::StaticClass(),
		};
		UWorld& World = Fixture.Spawner.GetWorld();
		for (UClass* Class : Classes)
		{
			AActor* Node = nullptr;
			{
				TGuardValue<bool> AsCommandlet(PRIVATE_GIsRunningCommandlet, true);
				Node = World.SpawnActor<AActor>(Class);
			}
			ASSERT_THAT(IsNotNull(Node, *Class->GetName()));
		}
	}
};

#endif // WITH_DEV_AUTOMATION_TESTS
