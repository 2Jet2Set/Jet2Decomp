/* JSRF Decompilation: JSRF/Actor/CSpreadingFire.hpp
Declarations for the object at 0x000DA1E0 (see CSpreadingFire.cpp): the action
CSpreadingFire (vtable 0x001CE658, 0x6C4 bytes) that burns where the flame
jet hit the stage, spreads flame by flame and plays its sound.
*/

#ifndef CSPREADINGFIRE_HPP
#define CSPREADINGFIRE_HPP

#include "../Mission/MissionPlayerState.hpp" // MissionPlayerState, g_missionPlayer, vDist, IsSoundPlaying, MissionRecord, vDistSquared
#include "../Stage/CSysTagManager.hpp" // CEffectManager
#include "../Player/CPlayer.hpp" // ColliderSphereQuery
#include "../Mission/CMissionGeometry.hpp" // vAddProd
#include "../Stage/CPointRegistry.hpp" // vNormalized
#include "../../MUSASHI/MMatrix.hpp"

// One flame: where it is and how often the fire spread from it (0: not yet, 1: once,
// 4: twice, 2: new, waits for the others)
struct Flame {
	D3DVECTOR position;  // 0x00
	UINT      state;     // 0x0C
};

struct CSpreadingFire : CActBase {
	int                 state;       // 0x44, 0 spreads, 1 burns on, 3 ends
	DWORD               unused_0x48;    // 0x48
	int                 counter;     // 0x4C
	D3DVECTOR           direction;   // 0x50, normalized, with y cleared
	UINT                head;        // 0x5C, where the next flame goes
	UINT                tail;        // 0x60, the oldest flame
	Flame   flames[0x3C];      // 0x64
	CollisionQuery      query;       // 0x424
	ColliderSphereQuery spheres[0x10]; // 0x468, the collider is at +8 of each
	D3DVECTOR           segmentFrom;   // 0x6A8, the segment that is tested against the stage
	D3DVECTOR           segmentTo;   // 0x6B4
	int                 handle;      // 0x6C0, the sound that RequestSound started

	CSpreadingFire(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction);
	virtual ~CSpreadingFire();                          // 0x000DA360, scalar deleting destructor 0x000DA6E0
	virtual void Exec0Default();                         // 0x000DA8D0
	virtual void Exec1Default();                         // 0x000DA700, a tail call of 0x000DA3E0

	void AddFlame();
	int  PickFlame();
	void QueueFlameQueries();
};

// Makes the fire at a place, spreading in a direction
void __cdecl MakeSpreadingFire(D3DVECTOR * position, D3DVECTOR * direction);

#endif
