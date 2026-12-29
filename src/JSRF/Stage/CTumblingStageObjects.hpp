/* JSRF Decompilation: JSRF/Stage/CTumblingStageObjects.hpp
Declarations for the object at 0x000AB2A0 (see CTumblingStageObjects.cpp): the set
CTumblingStageObjects (vtable 0x001CD6A0) of placed stage objects that are thrown
when touched, tip over, bounce, slide and come to rest.
*/

#ifndef CTUMBLINGSTAGEOBJECTS_HPP
#define CTUMBLINGSTAGEOBJECTS_HPP

#include "CShatteringStageObjects.hpp" // CShatteringStageObjects, ShatteringObject
#include "CSysTagManager.hpp" // CEffectManager
#include "../Player/PlayerHelpers.hpp" // vNorm
#include "../../MUSASHI/MMatrix.hpp"


// The parameter block of the factory MakeStageObjects: a placement and the kind
// of object (the factory's second argument is repeated after the placement)
struct StageObjectSpawn {
	StageObjectPlacement placement;
	int                   kind;
	int                   unused_0x2C;
};
struct StageObjectSpawnList {
	StageObjectSpawn * spawns;
	UINT               count;
};

// Record of the stage object file (FileGet kind 5, entry 2, 0x30 bytes) that
// selects the object: the layout of ShatteringObjectRecord, with the members that the
// set reads as floats declared as such
struct TumblingObjectRecord {
	DWORD     modelKey;           // key of the model (FileGet kind 2)
	int       unused_0x04;
	int       trailEffect;           // kind of the effect in flight, -1 for none
	int       soundCue;           // -1 for none
	float     tiltAngle;
	float     gravity;
	float     friction;
	UINT      flags;              // 0x1C
	D3DVECTOR trailOffset;              // place of the effect on the object
	float     colliderRadius;           // radius, or 0 to take the model's
};

// One object of CTumblingStageObjects (0x1D0 bytes)
struct TumblingObject {
	UINT                  flags;          // 0x00
	int                   fallFrames;         // frames in state 3
	int                   state;          // 0x08
	int                   regionVisible;       // seen by the draw list
	int                   drawn;
	int                   inView;
	StageObjectPlacement placement;      // 0x18
	TumblingObjectRecord         data;  // 0x40
	int                   regionHandle;       // handle from CStageRegions::FindRegion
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
	int                   trailEffectHandle;       // tag of the effect in CEffectManager, -1 for none
	D3DVECTOR             trailDirection;
	UINT                  fileIndex;      // 0xE4
	int                   soundHandle;
	float                 radius;         // 0xEC
	int                   alpha;          // 0xF0
	float                 matrix[16];     // 0xF4
	int                   visibility;
	float                 depth;      // depth of the model, becomes the action's m_fZ
	eACTID                childActID;     // 0x13C, the action the factory made
	CollisionQuery        query;          // 0x140
	SegmentHits           traceHits;      // 0x184
	ColliderSphereQuery   sphereQuery;    // 0x194
	ColliderSphere        collider;       // 0x1B8
};

// The action with vtable 0x001CD6A0: a set of placed stage objects that are thrown when
// touched, tip over, bounce, slide and come to rest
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

// Makes the object of the given kind (0 to 7) for a set of placements and
// returns its action ID
eACTID MakeStageObjects(CActBase * lpParent, UINT kind, void * placements, UINT count);

// A second random number generator, used for the speed of the shards
extern FRNG g_stageObjectRng;

#endif
