/* JSRF Decompilation: JSRF/Graffiti/ShockRing.hpp
Declarations for the object at 0x000EAD20 (see ShockRing.cpp): the action
CShockRing (vtable 0x001CEE90), a model drawn with a vertex shader of
CMusashi in the pass 11, derived from CActBase.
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

	CShockRing(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);   // 0x000EAD20
	virtual ~CShockRing();                                       // 0x000EADE0, scalar deleting destructor 0x000EB1E0
	virtual void Exec0Default();                                   // 0x000EB200
	virtual void Exec1Default();                                   // inline, an empty body folded into 0x00011C90
	virtual void DrawListDefault(unsigned phase);                // 0x000EAE40
	virtual void DrawListFreezeCam(unsigned phase);              // inline, folded into 0x000B3DE0
	virtual void DrawListUncoveredPause(unsigned phase);         // inline, folded into 0x000B3DE0

	void PlaceColliderSpheres();
};

#endif
