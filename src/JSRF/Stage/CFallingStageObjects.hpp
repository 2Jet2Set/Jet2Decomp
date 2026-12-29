/* JSRF Decompilation: JSRF/Stage/CFallingStageObjects.hpp
Declarations for the object at 0x000A82D0 : the mission
manager's child 0xB, two CPlayer helpers and the constructor and destructor of
the action with vtable 0x001CD608 (CFallingStageObjects, a set of placed stage objects
that fall, bounce off the stage and come to rest; its other methods are in
CShatteringStageObjects). Its scalar deleting destructor (0x000A9810) is generated with
the vtable here, so its claim is in CFallingStageObjects.cpp although the original
places it among the methods.
*/

#ifndef CFALLINGSTAGEOBJECTS_HPP
#define CFALLINGSTAGEOBJECTS_HPP

#include "../Mission/CMission.hpp" // CPlayerSlots
#include "../Player/CPlayer.hpp" // CPlayerInput, CPlayer, ColliderSphere
#include "../Effect/CLensFlare.hpp" // AABB, CollisionQuery
#include "CSysTagManager.hpp" // CStageObjectManager
#include "../../MUSASHI/MMatrix.hpp"

// Record of the stage object file (FileGet type 6, kind 5, 0x40 bytes) that
// the placement of an object selects
struct FallingObjectRecord {
	DWORD  modelKey;           // key of the model (FileGet kind 2)
	DWORD  unused_0x04;
	int    collisionKey;           // key of the collision file (FileGet kind 4), -1 for none
	float  gravity;
	float  friction;
	float  rollThresholdZ;
	float  rollThresholdX;
	UINT   flags;              // 0x1C
	DWORD  unused_0x20;
	float  radiusScale;
	DWORD  unused_0x28;
	int    soundCue;           // -1 for none
	BYTE   pad_0x30[0x40 - 0x30];
};

// Placement of one object in the stage (0x28 bytes, the table the constructor gets)
struct StageObjectPlacement {
	D3DVECTOR position;        // 0x00
	int       angles[3];       // 0x0C
	float     scale[3];        // 0x18, [0] also scales the collision sphere
	UINT      id;              // 0x24, file number * 0x400 + index in the file
};

// One object of CFallingStageObjects (0x1CC bytes)
struct FallingObject {
	UINT                  flags;          // 0x00
	DWORD                 fallFrames;
	int                   state;          // 0x08
	int                   regionVisible;
	int                   drawn;
	int                   inView;
	UINT                  fileIndex;      // 0x18
	int                   soundHandle;
	StageObjectPlacement placement;      // 0x20
	FallingObjectRecord      data;           // 0x48
	int                   regionHandle;       // handle from CStageRegions::FindRegion
	float                 lightValue;
	CModel * model;       // 0x90
	D3DVECTOR             position;       // 0x94
	int                   angles[3];      // 0xA0
	float                 scale[3];       // 0xAC
	D3DVECTOR             previous;       // 0xB8
	D3DVECTOR             lastPosition;
	D3DVECTOR             velocity;       // 0xD0
	float                 radius;         // 0xDC
	int                   alpha;
	float                 matrix[16];     // 0xE4
	int                   visibility;
	float                 depth;      // depth of the model, becomes the action's m_fZ
	CollisionQuery        query;          // 0x12C
	SegmentHits           traceHits;      // 0x170
	ColliderSphereQuery   sphereQuery;    // 0x180
	ColliderSphere        collider;       // 0x1A4
	CollisionTreeNode *                collisionFile;      // collision file (FileGet kind 4)
	ObjectCollisionNode *                collisionObject;      // its collision object (CSysColiManager::MakeObject)
	ObjectCollisionEntry collisionEntry;   // registered each frame with CSysColiManager
};

// The action with vtable 0x001CD608: a set of placed stage objects that fall,
// bounce off the stage and rest
struct CFallingStageObjects : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_FALL = 3,
		STATE_WAIT_HIDDEN = 5,
		STATE_GONE = 10
	};

	// Bits of flags
	enum {
		FLAG_THROWN = 0x20000000,
		FLAG_FLAT   = 0x80000000
	};

	// Bits of the record's flags
	enum {
		RECORD_ON_PLACE = 0x1000000, // its sphere lies on the place, not around it
		RECORD_NO_LIFT  = 0x2000000, // by a touch
		RECORD_NO_ROLL  = 0x4000000,
		RECORD_PART     = 0x8000000  // made by a CStageParentObject: hidden until it throws it
	};

	FallingObject * objects; // 0x44
	UINT           count;   // 0x48

	CFallingStageObjects(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placements, UINT count);
	virtual ~CFallingStageObjects();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	BOOL CheckLyingFlat(UINT index);
	void SetObjectFlags(UINT index, UINT which, UINT mask, BOOL set);
	void ThrowObject(UINT index, UINT unused, D3DVECTOR * direction);
};

#include "../../MUSASHI/CurveBase.hpp"

// Tables of points that CPlayer::CreateCurves hands to MakeCubicCurve
extern float g_jumpCurvePoints[13][4];
extern float g_unusedBlendCurvePoints[11][4];
extern float g_blendCurvePoints[][4];

#endif
