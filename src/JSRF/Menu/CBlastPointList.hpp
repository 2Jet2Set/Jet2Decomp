/* JSRF Decompilation: JSRF/Menu/CBlastPointList.hpp
CBlastPointList, the action that keeps the places of a mission record that go off, and CBlastPoint, one of
them.
*/

#ifndef CBLASTPOINTLIST_HPP
#define CBLASTPOINTLIST_HPP

#include "../Mission/MissionPlayerState.hpp" // MissionPlayerState, g_missionPlayer, vDist
#include "../Mission/MissionObjectManager.hpp" // MissionRecord

// Makes the effect at a place (called with these three arguments)
void MakeExplosion(CActBase * parent, D3DVECTOR * position, UINT kind);

// A place of the list: it waits until the player is near (or another place
// that went off is), counts down and goes off. The state functions are the
// slots 0 to 3, the one that runs them is slot 5.
struct CBlastPoint {
	// By g_blastPointStates
	enum {
		STATE_WAIT_FOR_PLAYER,
		STATE_COUNT_DOWN,
		STATE_EXPLODE,
		STATE_FINISH
	};

	D3DVECTOR *     position;  // 0x04, a place of the record
	int             state;     // 0x08, 0 waits, 1 counts, 2 goes off, 3 is done
	float           distance;  // 0x0C, to the player
	int             active;    // 0x10, 0 once it is done
	int             triggered; // 0x14, set by another place that went off close by
	UINT            counter;   // 0x18
	CBlastPoint *  next; // 0x1C

	CBlastPoint(D3DVECTOR * place);
	virtual void WaitForPlayer();
	virtual void CountDown();
	virtual void Explode();
	virtual void Finish();
	virtual ~CBlastPoint();
	virtual void UpdateState();
};

struct CBlastPointList : CActBase {
	CBlastPoint * first; // 0x44

	CBlastPointList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, MissionRecord * record);
	virtual ~CBlastPointList();
	virtual void Exec0Default();
};

// Makes the list of places of a record
void __cdecl MakeBlastPointList(CActBase * parent, MissionRecord * record);

#endif
