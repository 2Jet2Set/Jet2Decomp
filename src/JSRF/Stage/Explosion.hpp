/* JSRF Decompilation: JSRF/Stage/Explosion.hpp
Declarations for the object at 0x000C6B90 (see Explosion.cpp): the explosions, which hurt the player who touches them. CExplosion (vtable
0x001CE078, 0x70 bytes) is their base; CLargeExplosion, CSmallExplosion, CLargeExplosion2
and CSmallExplosion2 are four kinds of it that differ in the effect, the lifetime
and the sphere of the collider.
*/

#ifndef EXPLOSION_HPP
#define EXPLOSION_HPP

#include "../Player/CPlayer.hpp" // CPlayer, ColliderSphereQuery
#include "CSysTagManager.hpp" // CEffectManager
#include "../Mission/MissionPlayerState.hpp" // MissionPlayerState
#include "../../MUSASHI/MMatrix.hpp"

struct CExplosion : CActBase {
	int                 handle;   // 0x44, the effect that CEffectManager::CreateEffect started
	int                 counter;  // 0x48, frames left
	ColliderSphereQuery query;    // 0x4C, the collider is at 0x54

	CExplosion(CActBase * lpParent, eACTID ActID, eACTFLAG Flags) : CActBase(lpParent, ActID, Flags) {}
	virtual ~CExplosion();                                   // 0x000C6B90, scalar deleting destructor 0x000C71F0
	virtual void Exec0Default();                            // 0x000C6BF0
};

struct CLargeExplosion : CExplosion {
	CLargeExplosion(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);   // 0x000C6C40
};

struct CSmallExplosion : CExplosion {
	CSmallExplosion(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);    // 0x000C6D60
};

struct CLargeExplosion2 : CExplosion {
	CLargeExplosion2(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);   // 0x000C6E70
};

struct CSmallExplosion2 : CExplosion {
	CSmallExplosion2(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);    // 0x000C6F90
};

void MakeExplosion(CActBase * parent, D3DVECTOR * position, UINT kind);

#endif
