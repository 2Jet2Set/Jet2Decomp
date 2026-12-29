/* JSRF Decompilation: JSRF/Actor/CSpreadingFire.hpp
CSpreadingFire (vtable 0x001CE658): a fire that spreads flame by flame from where a CFlameJet hit the stage,
with a sound that follows the newest flame.
*/

#ifndef CSPREADINGFIRE_HPP
#define CSPREADINGFIRE_HPP

#include "../Mission/MissionPlayerState.hpp" // MissionPlayerState, g_missionPlayer, vDist, IsSoundPlaying, MissionRecord
#include "../Stage/CSysTagManager.hpp" // CEffectManager
#include "../Player/CPlayer.hpp" // ColliderSphereQuery
#include "../Mission/CMissionGeometry.hpp"
#include "../Stage/CPointRegistry.hpp"
#include "../../MUSASHI/MMatrix.hpp"

// One flame: where it is and how often the fire spread from it
struct Flame {
	enum {
		STATE_READY,
		STATE_SPREAD_ONCE,
		STATE_NEW,         // waits until the older ones are spent
		STATE_SPENT = 4
	};

	D3DVECTOR position;  // 0x00
	UINT      state;     // 0x0C, STATE_
};

struct CSpreadingFire : CActBase {
	enum {
		STATE_SPREADS,
		STATE_BURNS,
		STATE_ENDS = 3
	};

	int                 state;       // 0x44
	DWORD               unused_0x48;    // 0x48
	int                 counter;     // 0x4C
	D3DVECTOR           direction;   // 0x50, along the ground, unit length
	UINT                head;        // 0x5C, where the next flame goes
	UINT                tail;        // 0x60, the oldest flame
	Flame   flames[0x3C];      // 0x64
	CollisionQuery      query;       // 0x424
	ColliderSphereQuery spheres[0x10]; // 0x468, for the flames near the player
	D3DVECTOR           segmentFrom;   // 0x6A8, the line that is tested against the stage
	D3DVECTOR           segmentTo;   // 0x6B4
	int                 handle;      // 0x6C0, the sound

	CSpreadingFire(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction);
	virtual ~CSpreadingFire();
	virtual void Exec0Default();
	virtual void Exec1Default();

	void AddFlame();
	int  PickFlame();
	void QueueFlameQueries();
};

void __cdecl MakeSpreadingFire(D3DVECTOR * position, D3DVECTOR * direction);

#endif
