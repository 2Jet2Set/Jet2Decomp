/* JSRF Decompilation: JSRF/Stage/CTumblingStageObjects.hpp
CTumblingStageObjects (vtable 0x001CD6A0): a set of placed stage objects that are thrown when they are
touched, tip over, slide and come to rest.
*/

#ifndef CTUMBLINGSTAGEOBJECTS_HPP
#define CTUMBLINGSTAGEOBJECTS_HPP

#include "CShatteringStageObjects.hpp" // CShatteringStageObjects, ShatteringObject
#include "CSysTagManager.hpp" // CEffectManager
#include "../Player/PlayerHelpers.hpp" // vNorm
#include "../../MUSASHI/MMatrix.hpp"


// A stage object to make: its kind and placement
struct StageObjectSpawn {
	StageObjectPlacement placement;
	int                   kind;
	int                   unused_0x2C;
};
struct StageObjectSpawnList {
	StageObjectSpawn * spawns;
	UINT               count;
};

// The record of the stage object file that the placement of an object selects
struct TumblingObjectRecord {
	DWORD     modelKey;
	int       unused_0x04;
	int       trailEffect;           // an eEFFECT, -1 for none
	int       soundCue;           // -1 for none
	float     tiltAngle;
	float     gravity;
	float     friction;
	UINT      flags;              // 0x1C
	D3DVECTOR trailOffset;              // on the object
	float     colliderRadius;           // 0 to take the model's
};

struct TumblingObject {
	UINT                  flags;          // 0x00
	int                   fallFrames;         // in STATE_FALL
	int                   state;          // 0x08
	int                   regionVisible;
	int                   drawn;
	int                   inView;
	StageObjectPlacement placement;      // 0x18
	TumblingObjectRecord         data;  // 0x40
	int                   regionHandle;
	float                 lightValue;
	CModel * model;       // 0x78
	D3DVECTOR             position;       // 0x7C
	int                   angles[3];      // 0x88
	float                 scale[3];       // 0x94
	D3DVECTOR             previous;       // 0xA0
	D3DVECTOR             lastPosition;
	D3DVECTOR             velocity;       // 0xB8
	float                 hitSpeed;
	int                   tiltsLeft;
	int                   spinAngle;
	float                 spinSpeed;
	int                   trailEffectHandle;       // -1 for none
	D3DVECTOR             trailDirection;
	UINT                  fileIndex;      // 0xE4
	int                   soundHandle;
	float                 radius;         // 0xEC
	int                   alpha;          // 0xF0
	float                 matrix[16];     // 0xF4
	int                   visibility;
	float                 depth;      // becomes the action's m_fZ
	eACTID                childActID;     // 0x13C, the bouncing object on top, for two models
	CollisionQuery        query;          // 0x140
	SegmentHits           traceHits;      // 0x184
	ColliderSphereQuery   sphereQuery;    // 0x194
	ColliderSphere        collider;       // 0x1B8
};

struct CTumblingStageObjects : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_FALL = 3,
		STATE_WAIT_HIDDEN = 5,
		STATE_SLIDE = 8,
		STATE_GONE = 10
	};

	// Bits of flags
	enum {
		FLAG_THROWN = 0x8000000,
		FLAG_TRAIL  = 0x20000000, // has been made
		FLAG_TILTED = 0x40000000  // as far as it goes
	};

	// Bits of the record's flags
	enum {
		RECORD_PART       = 0x10000000, // made by a CStageParentObject: hidden until it throws it
		RECORD_NO_HEADING = 0x20000000  // of its placement or of who touched it
	};

	TumblingObject * objects; // 0x44
	UINT           count;   // 0x48

	CTumblingStageObjects(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placements, UINT count);
	virtual ~CTumblingStageObjects();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void SetObjectFlags(UINT index, UINT which, UINT mask, BOOL set);
	void ThrowObject(UINT index, UINT unused, D3DVECTOR * direction);
};

// Makes the action for a set of placements by the kind, 0 to 7, and returns its id
eACTID MakeStageObjects(CActBase * lpParent, UINT kind, void * placements, UINT count);

// A random number generator of the stage objects' own
extern FRNG g_stageObjectRng;

#endif
