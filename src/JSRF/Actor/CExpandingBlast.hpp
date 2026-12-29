/* JSRF Decompilation: JSRF/Actor/CExpandingBlast.hpp
Declarations for the object at 0x000D0680 (see CExpandingBlast.cpp): the attack
 CExpandingBlast (vtable 0x001CE400, 0x98 bytes), a blast that grows
with its animation, flickers through eight textures and fades, with a damage sphere
of the same size.
*/

#ifndef CEXPANDINGBLAST_HPP
#define CEXPANDINGBLAST_HPP

#include "CHomingTrail.hpp" // CModel, vDiff, vNormalized
#include "../Mission/CMissionGeometry.hpp" // CMissionGeometry
#include "../Mission/MissionObjectManager.hpp" // g_missionGeometry
#include "../../MUSASHI/MMatrix.hpp"

BOOL SampleBonePose(struct Motion * anim, float frame, UINT bone, struct AnimPose * out);

// The effect (0x98 bytes)
struct CExpandingBlast : CActBase {
	D3DVECTOR            position;    // 0x44
	float                scale;       // 0x50
	float                fade;        // 0x54
	UINT                 index;       // 0x58, the texture of the flicker
	int                  angle;       // 0x5C
	CModel *           model1;        // 0x60
	CModel *           model2;        // 0x64
	DWORD *              textureKeys; // 0x68, of the file; the second model flickers through 3 to 10
	Motion *              animation;   // 0x6C
	float                frame;       // 0x70
	ColliderSphereQuery  query;       // 0x74, the collider is at 0x7C

	CExpandingBlast(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position);
	virtual ~CExpandingBlast();                               // 0x000D07A0, scalar deleting destructor 0x000D0A60
	virtual void Exec0Default();                            // 0x000D0800
	virtual void DrawListDefault(unsigned phase);         // 0x000D08F0
	virtual void DrawListFreezeCam(unsigned phase);       // inline, folded into 0x000B3DE0
	virtual void DrawListUncoveredPause(unsigned phase);  // inline, folded into 0x000B3DE0
};

int MakeExpandingBlast(CActBase * parent, D3DVECTOR * position);

inline void CExpandingBlast::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CExpandingBlast::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

#endif
