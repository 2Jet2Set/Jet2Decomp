/* JSRF Decompilation: JSRF/Stage/Explosion.hpp
CExplosion (vtable 0x001CE078) and its four kinds, which differ in effect, sound, duration and size:
CLargeExplosion (vtable 0x001CE0B8), CSmallExplosion (vtable 0x001CE0F8), CLargeExplosion2 (vtable 0x001CE138)
and CSmallExplosion2 (vtable 0x001CE178).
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
	virtual ~CExplosion();
	virtual void Exec0Default();
};

struct CLargeExplosion : CExplosion {
	CLargeExplosion(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);
};

struct CSmallExplosion : CExplosion {
	CSmallExplosion(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);
};

struct CLargeExplosion2 : CExplosion {
	CLargeExplosion2(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);
};

struct CSmallExplosion2 : CExplosion {
	CSmallExplosion2(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);
};

enum eEXPLOSION {
	eEXPLOSION_LARGE,
	eEXPLOSION_SMALL,
	eEXPLOSION_LARGE2,
	eEXPLOSION_SMALL2
};

void MakeExplosion(CActBase * parent, D3DVECTOR * position, UINT kind);

#endif
