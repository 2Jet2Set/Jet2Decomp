/* JSRF Decompilation: JSRF/Menu/CBlastPointList.hpp
Declarations for the object at 0x000DA940 (see CBlastPointList.cpp): the action
CBlastPointList (vtable 0x001CE6A0, 0x48 bytes) that holds a list of places and
the element class CBlastPoint (vtable 0x001CE6E0, 0x20 bytes) of its list.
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
	D3DVECTOR *     position;  // 0x04, a place of the record
	int             state;     // 0x08, 0 waits, 1 counts, 2 goes off, 3 is done
	float           distance;  // 0x0C, to the player
	int             active;    // 0x10, 0 once it is done
	int             triggered; // 0x14, set by another place that went off close by
	UINT            counter;   // 0x18
	CBlastPoint *  next; // 0x1C

	CBlastPoint(D3DVECTOR * place);
	virtual void WaitForPlayer();                      // 0x000DAA70
	virtual void CountDown();                          // 0x000DAAB0
	virtual void Explode();                            // 0x000DAAE0
	virtual void Finish();                             // 0x000DAB00
	virtual ~CBlastPoint();                        // scalar deleting destructor 0x000DAC00
	virtual void UpdateState();                             // 0x000DAA40
};

struct CBlastPointList : CActBase {
	CBlastPoint * first; // 0x44

	CBlastPointList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, MissionRecord * record); // 0x000DAB10
	virtual ~CBlastPointList();                        // 0x000DA940, scalar deleting destructor 0x000DABE0
	virtual void Exec0Default();                         // 0x000DA9B0
};

// Makes the list of places of a record
void __cdecl MakeBlastPointList(CActBase * parent, MissionRecord * record);

#endif
