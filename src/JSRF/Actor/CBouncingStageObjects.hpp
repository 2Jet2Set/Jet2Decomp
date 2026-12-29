/* JSRF Decompilation: JSRF/Actor/CBouncingStageObjects.hpp
Declarations for the object at 0x000BBD10 (the action with vtable
0x001CDAA0, CBouncingStageObjects): a set of placed stage objects of kind 8 (record
kind 7 of the stage object file) that fall, bounce off the stage and rest, as
CFallingStageObjects (CFallingStageObjects) does. The members SetObjectFlags and ThrowObject
are called by CStageParentObject (CStageParentObject) as members of CBouncingStageObjects,
which is this class.
*/

#ifndef CBOUNCINGSTAGEOBJECTS_HPP
#define CBOUNCINGSTAGEOBJECTS_HPP

#include <string.h>
#include "../Stage/CShatteringStageObjects.hpp" // CModel, CollisionPlane, PlayObjectSound, MakePlane, DistanceToPlane
#include "../Player/PlayerHelpers.hpp" // vNorm, vDot
#include "../../MUSASHI/MMatrix.hpp"

int IsSortedModel(UINT modelKey);
int rint(float x);

// Record of the stage object file (FileGet type 6, kind 5, entry 7, 0x40 bytes)
// that the placement of an object selects
struct BouncingStageRecord {
	UINT  flags;        // 0x00
	int   modelKey;     // 0x04, FileGet kind 2
	DWORD pad_0x08[2];
	float gravity;      // 0x10, taken off the vertical speed each frame; 1.5 less this is the share of it kept per contact
	float friction;     // 0x14, fraction of the speed along x and z lost per contact
	float spinSpeedZ;     // below this speed along z the object turns back to rest
	float spinSpeedX;     // the same along x
	float rest[3];      // 0x20, the angle (degrees) the three axes turn back to
	float extentX;           // extents that SetRestLift turns to a lift
	float extentY;
	float extentZ;
	int   effect;       // 0x38, effect for PlayObjectSound, -1 for none
	DWORD unused_0x3C;
};

// One object of CBouncingStageObjects (0x1D0 bytes)
struct BouncingStageObject {
	BOOL                  active;        // 0x00, 0 where a nested set took over
	DWORD                 counter;
	int                   state;         // 0x08
	int                   region;
	float                 lightValue;       // copied to the model before it is drawn
	int                   regionVisible; // set by the draw list when its region is visible
	int                   inView;      // set when drawn in view this frame
	int                   visible;
	StageObjectPlacement placement;     // 0x20
	BouncingStageRecord      data;          // 0x48
	CModel *   model;           // 0x88
	UINT                  fileIndex;     // 0x8C
	int                   soundHandle;      // last result of PlayObjectSound
	UINT                  flags;         // 0x94, also 0x80000000 once touched, which nothing reads
	D3DVECTOR             position;      // 0x98
	float                 lift;      // how far the model is lifted
	int                   angles[3];     // 0xA8
	float                 scale[3];      // 0xB4
	D3DVECTOR             previous;      // 0xC0
	D3DVECTOR             lastPosition;
	D3DVECTOR             velocity;      // 0xD8
	int                   extraAngles[3];
	float                 radius;        // 0xF0
	int                   alpha;         // 0xF4
	float                 matrix[16];    // 0xF8
	int                   visibility;     // result of GetModelVisibility
	float                 depth;     // depth from GetModelVisibility, becomes m_fZ
	CollisionQuery        query;         // 0x140
	SegmentHits                  contacts;
	ColliderSphereQuery   sphereQuery;   // 0x194
	ColliderSphere        collider;      // 0x1B8
};

// The action with vtable 0x001CDAA0 (0x4C bytes)
struct CBouncingStageObjects : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_FALL = 3,
		STATE_WAIT_HIDDEN = 5,
		STATE_GONE = 10
	};

	// Bits of flags
	enum {
		FLAG_THROWN   = 0x8000000,
		FLAG_ON_STAGE = 0x20000000 // touched the stage in this frame
	};

	// Bits of the record's flags
	enum {
		RECORD_PART             = 0x400000,  // made by a CStageParentObject: hidden until it throws it
		RECORD_TURNS_FROM_PLACE = 0x20000000 // its angles start at those of the placement
	};

	BouncingStageObject * objects; // 0x44
	UINT              count;   // 0x48

	CBouncingStageObjects(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placements, UINT count);
	virtual ~CBouncingStageObjects();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void SetRestLift(UINT index);
	void SetObjectFlags(UINT index, UINT which, UINT mask, BOOL set);
	void ThrowObject(UINT index, UINT unused, D3DVECTOR * direction);
};

#endif
