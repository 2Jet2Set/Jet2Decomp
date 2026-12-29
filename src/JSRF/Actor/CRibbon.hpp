/* JSRF Decompilation: JSRF/Actor/CRibbon.hpp
CRibbon (vtable 0x001CF058): a ribbon of marks along a list of points, which CTrainMachine adds.
*/

#ifndef CRIBBON_HPP
#define CRIBBON_HPP

#include "../Effect/CLensFlare.hpp" // CModel
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Mission/CMissionGeometry.hpp" // vLerp, vAddProd
#include "../Player/PlayerHelpers.hpp" // vDiff
#include "CSquadEnemy.hpp"
#include "../Event/Action.hpp"
#include "../Player/Motion.hpp"
#include "../../MUSASHI/MMatrix.hpp"

int __cdecl ATan(float a, float b);

struct CRibbon : CActBase {
	// Bits of flags
	enum {
		FLAG_NO_NEW_POINT = 1 << 0, // since the last frame
		FLAG_FADES        = 1 << 1
	};

	D3DVECTOR           points[150];   // 0x44
	UINT                count;         // 0x74C
	UINT                flags;         // 0x750
	float               alpha;         // 0x754, 1, and falls once it fades
	CModel *          model;           // 0x758
	Motion *             animation;     // 0x75C
	float               frame;         // 0x760
	ColliderSphereQuery bodies[75];    // 0x764

	CRibbon(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * firstPoint);
	virtual ~CRibbon();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void AddPoint(D3DVECTOR * point);
};

// Returns the id of the action, -1 when none is free
int __cdecl CreateRibbon(D3DVECTOR * point);

#endif
