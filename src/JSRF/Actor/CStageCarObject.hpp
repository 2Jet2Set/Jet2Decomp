/* JSRF Decompilation: JSRF/Actor/CStageCarObject.hpp
CStageCarObject (vtable 0x001CDA60): a placed object of the car file with a collision file and, when its
record names one, a tag whose paint it draws. CStageSpawnGroup makes it.
*/

#ifndef CSTAGECAROBJECT_HPP
#define CSTAGECAROBJECT_HPP

#include "../Stage/CShatteringStageObjects.hpp" // CModel, GetModelVisibility, PlayObjectSound, RotateCoord
#include "../Stage/CMotionStageObjects.hpp" // ObjectCollisionNode
#include "../Stage/CSysTagManager.hpp" // g_lpTagManager, CSysTagManagerChild
#include "../../MUSASHI/MMatrix.hpp"

// The record of the car object file
struct StageCarRecord {
	DWORD unused_0x00;
	int   modelKey;    // 0x04, of the collision file too
	DWORD unused_0x08;
	int   effect;    // for PlayObjectSound, -1 for none
	DWORD unused_0x10;
	float radius;      // 0x14, 0 for the radius of the model
	float radiusScale;    // of the radius, for the collision sphere
	DWORD unused_0x1C;
};

struct CStageCarObject : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_FADE_OUT = 4, // and starts over
		STATE_DELETE = 10
	};

	// Bits of flags
	enum {
		FLAG_RIDDEN = 0x40000000
	};

	UINT                     flags;        // 0x44
	StageObjectPlacement    placement;    // 0x48
	StageCarRecord         data;         // 0x70
	int                      handle;       // 0x90
	UINT                     fileIndex;    // 0x94, never set
	int                      soundHandle;
	CModel *      model;          // 0x9C
	Motion *           motion;     // of the model
	float                    frame;
	BOOL                     hasTag;       // 0xA8
	CModel *      tagModel;       // 0xAC, drawn at the tag's marks
	Motion *           tagMotion;     // of the tag model
	float                    tagFrame;
	UINT                     tagID;        // 0xB8, in CSysTagManager
	D3DVECTOR                tagPosition;  // 0xBC
	float                    fade;         // 0xC8
	D3DVECTOR                position;     // 0xCC
	int                      angles[3];    // 0xD8
	float                    scale[3];     // 0xE4
	D3DVECTOR                previous;     // 0xF0
	D3DVECTOR                startPosition;
	D3DVECTOR                velocity;     // 0x108
	int                      alpha;        // 0x114
	float                    matrix[16];   // 0x118
	int                      visibility;    // an eMODELVISIBILITY
	float                    depth;    // becomes m_fZ
	int                      counter;
	int                      state;        // 0x164
	float                    radius;       // 0x168
	int                      stageID;
	ColliderSphereQuery      sphereQuery;  // 0x170
	ColliderSphere           collider;     // 0x194
	CollisionTreeNode *                   collisionFile; // 0x1AC
	ObjectCollisionNode *  collision;    // 0x1B0
	ObjectCollisionEntry entry;        // 0x1B4

	CStageCarObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement, int stageID, int unused, int unused2);
	virtual ~CStageCarObject();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
};

#endif
