/* JSRF Decompilation: JSRF/Stage/CStageObjectSet.hpp
CStageObjectSet (vtable 0x001CD910): a set of placed stage objects that stay where they are, with models,
motions, collision objects, effects and children.
*/

#ifndef CSTAGEOBJECTSET_HPP
#define CSTAGEOBJECTSET_HPP

#include "CTumblingStageObjects.hpp" // MakeStageObjects, StageObjectPlacement, CEffectManager, CModel
#include "CSysTagManager.hpp" // CEffectManager
#include "CMotionStageObjects.hpp" // ObjectCollisionNode, MotionEntryUpdate, ObjectCollisionEntry
#include "../Actor/CSwingDoors.hpp" // Motion
#include "CStageHitObject.hpp" // CStageHitObject, made one by one for the children of kind 6
#include "../Files/SaveData.hpp"      // g_SaveData
#include "../../MUSASHI/MMatrix.hpp"

// the callers pass 0 for unused
void GetRotationCoord(int * out, int unused);

// Whether a model has to be sorted
int IsSortedModel(UINT modelKey);

// The record of the stage object file that the placement selects
struct StageItemRecord {
	int       modelKey;      // 0x00, -1 for none
	int       motionKey;     // 0x04, -1 for none
	int       collisionKey;  // 0x08, -1 for none
	DWORD     flags;
	D3DVECTOR offset;        // 0x10, of the model from the placement
	float     angles[3];     // 0x1C, degrees
	int       children[16];  // 0x28, placement ids of the objects this one makes, -1 for none
	float     startFrame;      // of the motion
	float     speed;      // of the motion
	DWORD     effectKey;
	DWORD     unused_0x74;
};

struct StageItem {
	BOOL                  active;          // 0x00
	DWORD                 pad_0x04[2];
	int                   state;        // 0 sets up, 3 runs
	int                   kind;        // 0, or 1 with two motions
	StageObjectPlacement placement;       // 0x14
	StageItemRecord    record;          // 0x3C
	int                   regionHandle;        // -1 for none
	float                 lightValue;
	int                   visible;
	D3DVECTOR             translation;     // 0xC0, where the model is drawn
	int                   rotation[3];     // 0xCC
	D3DVECTOR             facing;        // of the placement, for the model 0x852
	D3DVECTOR             aheadPoint;        // the point 127 units ahead
	CModel *            model;             // 0xF0
	CModel *            secondModel;          // second model
	int                   effects[16];     // 0xF8, handles in CEffectManager, -1 for none
	int                   effectRunning;
	UINT                  railCount;       // 0x13C
	UINT *                rails;           // 0x140, one per collision file
	Motion *  motion;       // motion
	float                 frame;           // 0x148
	float                 speed;       // its speed
	Motion *              motions[2];      // of the model 0x86E
	float                 frames[2];       // 0x158
	float                 frameACopy;      // copy of frames[0]
	DWORD                 unused_0x164;
	float                 speeds[2];
	float                 poseMatrix[16];   // 0x170, the pose when drawing
	int                   visibility;       // an eMODELVISIBILITY
	float                 depth;       // becomes m_fZ
	float                 matrix[16];      // 0x1B8
	eACTID                childActions[16]; // 0x1F8, the actions made for the children
	CollisionTreeNode *   collisionFile;       // a defect: gets the id of the last child too
	ObjectCollisionNode * collisionObject;
	ObjectCollisionEntry collisionEntry;
};

struct CStageObjectSet : CActBase {
	// Bits of the record's flags
	enum {
		RECORD_NO_FADE        = 0x1000000,  // and drawn at any distance
		RECORD_NO_CULLING     = 0x10000000,
		RECORD_FACES_CAMERA   = 0x40000000, // each mesh of it
		RECORD_BACK_AND_FORTH = 0x80000000
	};

	StageItem * items; // 0x44
	UINT               count; // 0x48

	CStageObjectSet(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placements, UINT count);
	virtual ~CStageObjectSet();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void UpdateLoopingItem(UINT index);
	void UpdateTwoMotionItem(UINT index);
};

// The update functions of the two kinds; index is the number of the item
typedef void (CStageObjectSet::* StageItemUpdate)(UINT index);
extern StageItemUpdate g_itemUpdateMethods[2];

#endif
