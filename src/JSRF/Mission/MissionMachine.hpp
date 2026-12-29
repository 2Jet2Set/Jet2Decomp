/* JSRF Decompilation: JSRF/Mission/MissionMachine.hpp
Declarations for the object at 0x000C3D90 (see MissionMachine.cpp): the state
machines of the mission objects. CAttackMachine (vtable 0x001CDDA4) is their
abstract base, CSquadAttack and CChainAttack their two implementations; each
runs one of the state functions of a table by its state number.
*/

#ifndef MISSIONMACHINE_HPP
#define MISSIONMACHINE_HPP

#include "MissionObjectManager.hpp" // CMissionObject, CMissionMember, MissionPlayerState
#include "../../MUSASHI/MMatrix.hpp"

// What the state machines read of their parameters (0x14 bytes)
struct MissionStateParams {
	int     frames;   // 0x00, the number of frames
	int     turnFrames;       // 0x04
	int     startFrames;   // 0x08
	float   maxDistance;         // 0x0C
	int *   hopFrames;   // 0x10
};

// The record of the helper CChainAttack (0x24 bytes, g_bounceHelperParams)
struct HayashiAttackParams {
	int   stepFrames;   // 0x00, frames
	int   turnFrames;        // 0x04
	float radius;   // 0x08
	int   shots;
	int   windupFrames;
	int   attackCount;   // 0x14, the attacks of a turn of the chain
	int   shotWaitFrames;
	int   unused_0x1C;
	int   unused_0x20;
};

// The base: vtable slots 0 and 1 are pure, 2 and 3 do nothing. Its constructor is written: a derived
// constructor that is the first in its file does not wait for one the compiler would write (0x000F2710).
struct CAttackMachine {
	CAttackMachine() {}
	virtual void Exec0() = 0;
	virtual void Exec1() = 0;
	virtual void DrawList(unsigned phase) {}
	virtual void DrawListFreezeCam(unsigned phase) {}
	virtual ~CAttackMachine() {}                                          // 0x000C4070
};

struct CSquadAttack : CAttackMachine {
	CMissionObject *           owner; // 0x04
	int                      state;    // 0x08
	int                      counter;  // 0x0C
	CMissionMember *    current; // 0x10
	MissionStateParams * params;   // 0x14

	CSquadAttack();                                                   // 0x000C4090
	virtual void Exec0();                                     // 0x000C3D90
	virtual void Exec1() {}
	void Start();
	void WaitForChase();
	void SendNextMember();
	void RecallMembers();
	void WaitForReturn();
	void PredictPlayerPosition(D3DVECTOR * out);
};

struct CChainAttack : CAttackMachine {
	CMissionObject *           owner; // 0x04
	int                      state;    // 0x08
	int                      counter;  // 0x0C
	CMissionMember *    current; // 0x10
	HayashiAttackParams * params;  // 0x14
	int                      turnCounter; // 0x18

	CChainAttack();                                                   // 0x000C44D0
	virtual void Exec0();                                     // 0x000C41B0
	virtual void Exec1() {}
	void StartAtFirstMember();
	void WaitForChase();
	void StartShots();
	void PassTurn();
};

typedef void (CSquadAttack::*SquadAttackState)();
typedef void (CChainAttack::*ChainAttackState)();
extern SquadAttackState g_squadAttackStates[5];
extern ChainAttackState g_chainAttackStates[4];

#endif
