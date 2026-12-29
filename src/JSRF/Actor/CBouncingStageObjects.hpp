/* JSRF Decompilation: JSRF/Actor/CBouncingStageObjects.hpp
CBouncingStageObjects (vtable 0x001CDAA0): a set of placed stage objects that fall, bounce off the stage and
come to rest, as CFallingStageObjects does.
*/

#ifndef CBOUNCINGSTAGEOBJECTS_HPP
#define CBOUNCINGSTAGEOBJECTS_HPP

#include <string.h>
#include "../Stage/CShatteringStageObjects.hpp" // CModel, CollisionPlane, PlayObjectSound, MakePlane, DistanceToPlane
#include "../Player/PlayerHelpers.hpp"
#include "../../MUSASHI/MMatrix.hpp"

// The record of the stage object file that the placement selects
struct BouncingStageRecord {
	UINT  flags;        // 0x00
	int   modelKey;     // 0x04
	DWORD unused_0x08[2];
	float gravity;      // 0x10, taken off the vertical speed each frame; 1.5 less this is the share of it kept per contact
	float friction;     // 0x14, the share of the speed along x and z that a contact takes
	float spinSpeedZ;     // below this speed along z it turns back to rest
	float spinSpeedX;     // the same along x
	float rest[3];      // 0x20, the angles it turns back to, in degrees
	float extentX;           // for SetRestLift
	float extentY;
	float extentZ;
	int   effect;       // 0x38, for PlayObjectSound, -1 for none
	DWORD unused_0x3C;
};

struct BouncingStageObject {
	BOOL                  active;        // 0x00, 0 where a nested set took over
	DWORD                 counter;
	int                   state;         // 0x08
	int                   region;
	float                 lightValue;
	int                   regionVisible;
	int                   inView;      // drawn in this frame
	int                   visible;
	StageObjectPlacement placement;     // 0x20
	BouncingStageRecord      data;          // 0x48
	CModel *   model;           // 0x88
	UINT                  fileIndex;     // 0x8C
	int                   soundHandle;
	UINT                  flags;         // 0x94
	D3DVECTOR             position;      // 0x98
	float                 lift;      // of the model above the floor
	int                   angles[3];     // 0xA8
	float                 scale[3];      // 0xB4
	D3DVECTOR             previous;      // 0xC0
	D3DVECTOR             lastPosition;
	D3DVECTOR             velocity;      // 0xD8
	int                   extraAngles[3];
	float                 radius;        // 0xF0
	int                   alpha;         // 0xF4
	D3DMATRIX             matrix;    // 0xF8
	int                   visibility;     // an eMODELVISIBILITY
	float                 depth;     // becomes m_fZ
	CollisionQuery        query;         // 0x140
	SegmentHits                  contacts;
	ColliderSphereQuery   sphereQuery;   // 0x194
	ColliderSphere        collider;      // 0x1B8
};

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
		FLAG_ON_STAGE = 0x20000000, // touched the stage in this frame
		FLAG_TOUCHED  = 0x80000000  // which nothing reads
	};

	// Bits of the record's flags
	enum {
		RECORD_PART             = 0x400000,  // made by a CStageParentObject: hidden until it throws it
		RECORD_LIFT_BY_DEPTH    = 0x1000000, // these four are for SetRestLift: the extent along z counts, not along x
		RECORD_FALLS_SIDEWAYS   = 0x4000000, // about z, not x
		RECORD_LIFT_BY_EXTENTS  = 0x8000000, // no record of the disc has it
		RECORD_LIFT_BY_RADIUS   = 0x10000000,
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
