/* JSRF Decompilation: JSRF/Actor/ThrownPickup.hpp
CThrownPickup (vtable 0x001CE030): a pickup that flies off from an enemy.
*/

#ifndef THROWNPICKUP_HPP
#define THROWNPICKUP_HPP

#include "../Player/CPlayer.hpp" // CPickupList, MissionBinPickup
#include "../Mission/CMissionGeometry.hpp" // vProd, vAddProd
#include "../Player/PlayerHelpers.hpp" // vAdd, vSum, vDot
#include "Shot.hpp" // CollisionQuery
#include "../../MUSASHI/MMatrix.hpp"

eACTID spawnPickupList(CActBase * parent, MissionBinPickupList * pickupList);

// Where the two pickups go, to the right and to the left of the heading
extern D3DVECTOR g_pickupRightDirection;
extern D3DVECTOR g_pickupLeftDirection;

// Holds a CPickupList of one pickup and moves it, bouncing, over the stage
struct CThrownPickup : CActBase {
	enum {
		STATE_FLIES,
		STATE_LIES,
		STATE_ENDS
	};

	eACTID         pickupList;  // 0x44
	D3DVECTOR      previous;    // 0x48
	D3DVECTOR      position;    // 0x54
	D3DVECTOR      velocity;    // 0x60
	int            state;       // 0x6C
	UINT           settleFrames; // 0x70, since the second bounce
	UINT           flightFrames; // 0x74
	UINT           bounces;     // 0x78
	CollisionQuery query;       // 0x7C
	D3DVECTOR      center;      // 0xC0
	float          radius;      // 0xCC

	CThrownPickup(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * velocity, DWORD type);
	virtual void Exec0Default();
	virtual void Exec1Default();

	void PlaceQueryBox();
	void Bounce();
};

// Throws two pickups, to the left and to the right of the direction
void __cdecl SpawnPickupPair(D3DVECTOR * position, D3DVECTOR * direction);

#endif
