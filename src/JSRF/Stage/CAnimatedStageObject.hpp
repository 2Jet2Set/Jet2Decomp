/* JSRF Decompilation: JSRF/Stage/CAnimatedStageObject.hpp
Declarations for the object at 0x000AFEE0 (the action with vtable
0x001CD7F8, CAnimatedStageObject): one placed stage object made of up to ten animated
models. When something touches it, it plays its animations one after the
other.
*/

#ifndef CANIMATEDSTAGEOBJECT_HPP
#define CANIMATEDSTAGEOBJECT_HPP

#include "../Actor/CSwingDoors.hpp" // Motion, CModel, StageObjectPlacement, ColliderResult
#include "../Player/PlayerHelpers.hpp" // vNorm
#include "../../MUSASHI/MMatrix.hpp"

// One animation of the record: a model and the motion it plays
struct AnimationStep {
	int  model;      // 0x00, key of the model (FileGet kind 2), -1 for none
	int  motion;     // 0x04, key of the motion (FileGet kind 3), -1 for none
	DWORD unused_0x08;
	int  frames;     // 0x0C, how long the animation runs (state 3)
};

// Record of the stage object file (FileGet type 6, kind 5, 9) that the
// placement selects (0xB8 bytes)
struct AnimationSequence {
	UINT             flags;           // 0x00
	DWORD            unused_0x04;
	int              animCount;       // 0x08, number of animations in use
	int              collisionKey;    // 0x0C, key of the collision file (FileGet kind 4), -1 for none
	DWORD            unused_0x10;
	int              soundCue;        // 0x14, sound for PlayObjectSound, -1 for none
	AnimationStep anims[10];       // 0x18
};

// The action with vtable 0x001CD7F8
struct CAnimatedStageObject : CActBase {
	enum {
		STATE_SET_UP,
		STATE_WAIT,
		STATE_PLAY_IN_TURN = 3,
		STATE_FADE_OUT,         // and starts over
		STATE_PLAY_LAST = 8,
		STATE_DELETE = 10
	};

	// Bits of the record's flags
	enum {
		RECORD_STARTS     = 0x8000000,  // at once
		RECORD_HOLDS_LAST = 0x10000000, // frame of the last animation
		RECORD_UNTOUCHED  = 0x20000000,
		RECORD_NO_FADE    = 0x40000000,
		RECORD_BLENDED    = 0x80000000
	};

	int                      unused_0x44;
	StageObjectPlacement    placement;     // 0x48
	AnimationSequence         data;          // 0x70
	int                      regionHandle;     // handle from CStageRegions::FindRegion
	float                    lightValue;
	int                      regionVisible; // set by the draw list when its region is visible
	int                      visible;     // set when visible
	CModel *      model;           // 0x138, models[0]
	CModel *      models[10];      // 0x13C
	Motion *     motion;        // 0x164, motions[0]
	Motion *     motions[10];   // 0x168
	float                    frame;         // 0x190, frame of the playing motion
	int                      anim;          // 0x194, the animation playing
	int                      unused_0x198;
	UINT                     fileIndex;     // 0x19C
	int                      soundHandle;     // last result of PlayObjectSound
	D3DVECTOR                position;      // 0x1A4
	int                      angles[3];     // 0x1B0
	float                    scale[3];      // 0x1BC
	D3DVECTOR                sphereCenter;
	D3DVECTOR                homePosition;
	D3DVECTOR                velocity;      // 0x1E0
	int                      alpha;         // 0x1EC
	float                    matrix[16];    // 0x1F0
	int                      visibility;     // result of GetModelVisibility
	float                    depth;     // depth from GetModelVisibility, becomes m_fZ
	int                      counter;       // 0x238, frames in the animation
	UINT                     state;         // 0x23C
	float                    radius;        // 0x240
	ColliderSphereQuery      sphereQuery;   // 0x244
	ColliderSphere           collider;      // 0x268
	CollisionTreeNode *                   collisionFile;     // collision file (FileGet kind 4)
	ObjectCollisionNode *                   collisionObject;     // its collision object (CSysColiManager::MakeObject)
	ObjectCollisionEntry collisionEntry;     // registered each frame with CSysColiManager

	CAnimatedStageObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement);
	virtual ~CAnimatedStageObject();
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
