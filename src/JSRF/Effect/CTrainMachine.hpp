/* JSRF Decompilation: JSRF/Effect/CTrainMachine.hpp
Declarations for the object at 0x000F2090 (see CTrainMachine.cpp): the state
machine CTrainMachine (vtable 0x001CF040, 0xAC bytes) of the mission object, a
sibling of CSquadAttack (MissionMachine) on the abstract base CAttackMachine. It
runs the four effects/animations of the model of the object with the vtable
0x001CF02C (CTrain) from a table of 32 states.
*/

#ifndef CTRAINMACHINE_HPP
#define CTRAINMACHINE_HPP

#include "../Mission/MissionMachine.hpp" // CAttackMachine, CMissionObject
#include "CLensFlare.hpp" // Progress
#include "../Stage/CSysTagManager.hpp" // CEffectManager
#include "../Actor/CPathEnemy.hpp" // AnimationTable
#include "CTrain.hpp"
#include "CRibbon.hpp" // CRibbon, CreateRibbon
#include "../Player/RailModel.hpp" // CRailSlider, MakeRailSlider
#include "../Event/Action.hpp"
#include "../../MUSASHI/MMatrix.hpp"

// What the state machine reads of the object with the vtable 0x001CF02C (made
// together with it by the factory 0x000F1FC0, CTrain defines the rest)

struct CTrainMachine : CAttackMachine {
	CMissionObject *   owner; // 0x04
	int              state;       // 0x08
	int              counter;     // 0x0C
	int              unused_0x10;
	int              next;        // 0x14, the state that follows the pause of state 1
	int              effectStates[4]; // 0x18, per effect: 0 off, 1 starting, 2 running, 3 stopping
	int              gunStates[2]; // 0x28, the same for the two other animations
	UINT step;    // 0x30, the step of the sequence
	int effectIndex;    // 0x34, the effect of the step
	int              effects[12]; // 0x38, handles of CEffectManager::CreateEffect, three per effect
	int firstEffect;    // 0x68, the first of the two effects that run
	int secondEffect;    // 0x6C, the second
	int              ribbons[4];  // 0x70, ids of the CRibbon that CreateRibbon made
	CTrain *   body;        // 0x80
	int              effectSounds[4]; // 0x84, handles of the sounds, -1 for none
	int              ribbonSounds[4]; // 0x94
	int              gunSounds[2]; // 0xA4

	CTrainMachine(CMissionObject * owner);                 // 0x000F2710
	virtual ~CTrainMachine();                                    // 0x000F2770, scalar deleting destructor 0x000F2BF0
	virtual void Exec0();                                    // 0x000F2C10
	virtual void Exec1() {}

	void ChooseAttack();
	void Wait();
	void WaitForPair();
	void SlowForPair();
	void EndPairs();
	void WaitForSingle();
	void SlowForSingle();
	void EndSingles();
	void WaitForTriple();
	void SlowForTriple();
	void EndTriples();
	void WaitForGun();
	void SlowForGun();
	void EndGuns();
	void WaitForBothGuns();
	void SlowForBothGuns();
	void EndBothGuns();
	void PlaceEffect(int index, BOOL create);
	void Shoot(int index);
	void MoveEffects();
	void PlacePairRibbons();
	void PlaceSingleRibbon();
	void PlaceTripleRibbons();
	void ShootGun();
	void ShootBothGuns();
	void SetEffectState(int index, BOOL finish);
	void SetGunState(int index, BOOL finish);
	void StartPairs();
	void FeedPairRibbons();
	void StartSingles();
	void FeedSingleRibbon();
	void StartTriples();
	void FeedTripleRibbons();
	void StartGuns();
	void CloseGun();
	void StartBothGuns();
	void CloseBothGuns();
};

typedef void (CTrainMachine::*TrainMachineState)();

#endif
