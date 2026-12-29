/* JSRF Decompilation: JSRF/Graffiti/ShockRing.hpp
CShockRing, the ring that CRobo drops.
*/

#ifndef SHOCKRING_HPP
#define SHOCKRING_HPP

#include "../Mission/CPaintModel.hpp" // CModel, g_lighting, g_texIndexPerStage
#include "../Player/CPlayer.hpp" // ColliderSphereQuery
#include "../Files/EnemyFile.hpp"
#include "CRobo.hpp" // CMissionObject, MakeShockRing, vDiff, vNormalized
#include "../Stage/CFadingModel.hpp" // vMultNorm
#include "../Actor/CHeli.hpp" // ATan
#include "../../MUSASHI/MMatrix.hpp"

struct CShockRing : CActBase {
	D3DVECTOR           position;    // 0x44
	float               radius;        // 0x50
	float               alpha;         // 0x54, 1 until the radius is 200, 0 at 300
	float               unused_0x58;
	CModel *          model;         // 0x5C
	ColliderSphereQuery body;        // 0x60

	CShockRing(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);
	virtual ~CShockRing();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void PlaceColliderSpheres();
};

#endif
