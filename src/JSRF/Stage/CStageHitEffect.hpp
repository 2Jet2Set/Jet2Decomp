/* JSRF Decompilation: JSRF/Stage/CStageHitEffect.hpp
CStageHitEffect (vtable 0x001CDAE0): a placed stage object that makes an effect when it is hit and may have a
collision object.
*/

#ifndef CSTAGEHITEFFECT_HPP
#define CSTAGEHITEFFECT_HPP

#include "CMotionStageObjects.hpp" // ObjectCollisionNode, ObjectCollisionEntry, CModel, StageObjectPlacement
#include "CSysTagManager.hpp" // CEffectManager
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Player/PlayerHelpers.hpp" // vNorm
#include "../../MUSASHI/MMatrix.hpp"

extern BOOL g_alphaBlendEnabled;

// The record of the stage object file that the placement selects
struct StageHitEffectRecord {
	UINT  flags;         // 0x00
	int   modelKey;      // 0x04, -1 for none
	int   effectKey;     // 0x08, an eEFFECT, -1 for none
	int   collisionKey;  // 0x0C, -1 for none
	DWORD unused_0x10;
	float effectHeight;      // above the object
	float radius;        // 0x18, of the collision sphere
	int   effectKey2;    // 0x1C, a second one, made when the object is set up
};

struct CStageHitEffect : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_TOUCHED = 3,
		STATE_OFF = 10
	};

	// Bits of the record's flags
	enum {
		RECORD_OFF         = 0x20000000,
		RECORD_STAYS       = 0x40000000, // while anybody is in the sphere, moving or not
		RECORD_EFFECT_EACH = 0x80000000  // a new one for each touch
	};

	int                      unused_0x44;
	StageObjectPlacement    placement;     // 0x48
	StageHitEffectRecord         data;          // 0x70
	int                      region;      // -1 for none
	float                    lightValue;
	int                      regionVisible;
	int                      visible;
	CModel *      model;           // 0xA0
	DWORD                    unused_0xA4;
	DWORD                    unused_0xA8;
	int                      effect;        // 0xAC, handle in CEffectManager, -1 for none
	int                      effect2;       // 0xB0, the same for effectKey2
	D3DVECTOR                position;      // 0xB4
	int                      angles[3];     // 0xC0
	float                    scale[3];      // 0xCC
	D3DVECTOR                spherePosition;
	D3DVECTOR                homePosition;
	D3DVECTOR                velocity;
	int                      alpha;         // 0xFC
	float                    matrix[16];    // 0x100
	int                      visibility;     // an eMODELVISIBILITY
	float                    depth;     // depth from GetModelVisibility, becomes m_fZ
	int                      stateFrames;
	int                      state;         // 0x14C
	float                    radius;        // 0x150
	ColliderSphereQuery      sphereQuery;   // 0x154
	ColliderSphere           collider;      // 0x178
	CollisionTreeNode *                   collisionTree;
	ObjectCollisionNode *  collisionObject;
	ObjectCollisionEntry collisionEntry;

	CStageHitEffect(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement);
	virtual ~CStageHitEffect();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
};

#endif
