/* JSRF Decompilation: JSRF/Stage/CStageChildObject.hpp
CStageChildObject (vtable 0x001CD950): a stage object that CStageHitObject makes as its child. Once the parent
is hit it flies off, falls, comes to rest, plays a motion and fades out.
*/

#ifndef CSTAGECHILDOBJECT_HPP
#define CSTAGECHILDOBJECT_HPP

#include "CStageHitObject.hpp" // CStageHitObject (the parent), Motion, StageObjectPlacement, GetModelVisibility, PickContact
#include "CMotionStageObject.hpp" // NewAnimation, PoseTreeBlend
#include "../Effect/CLensFlare.hpp" // CModel, CollisionQuery
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../../MUSASHI/MMatrix.hpp"

// The record of the stage object file that the placement selects
struct StageChildRecord {
	UINT      flags;       // 0x00
	DWORD     modelKey;    // 0x04
	int       motionKey;   // 0x08, -1 for none
	int       motion2Key;  // 0x0C, -1 for none
	float     gravity;     // 0x10
	float     friction;    // 0x14, fraction of the speed lost per contact
	float     spinSpeedZ;    // below this speed along z the object settles its first turn
	float     spinSpeedX;    // the same along x
	D3DVECTOR offset;      // 0x20, of the object from the parent
	float     angles[3];   // 0x2C, degrees, the object's turn from the parent
	float     rest[3];     // 0x38, the angle (degrees) the three axes turn back to
	UINT      frames;      // 0x44, frames the object follows the parent after the hit
	DWORD     unused_0x48;
};

struct CStageChildObject : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_WAIT,        // the frames of the record
		STATE_FLY,
		STATE_BLEND,       // into the second motion
		STATE_PLAY_SECOND,
		STATE_FADE_OUT,
		STATE_GONE
	};

	// Bits of flags
	enum {
		FLAG_FLIES = 0x40000000,
		FLAG_SHOWN = 0x80000000
	};

	// Bits of the record's flags
	enum {
		RECORD_PASSES = 0x20000000, // through the stage, and goes when out of sight
		RECORD_SHOWN  = 0x40000000, // before the parent is hit
		RECORD_LOOPS  = 0x80000000
	};

	UINT                  flags;        // 0x44
	int                   followFrame;     // in STATE_WAIT
	int                   state;        // 0x4C
	StageObjectPlacement placement;    // 0x50
	StageChildRecord      data;         // 0x78
	int                   region;
	float                 lightValue;
	CModel *            model;          // 0xCC
	Motion *  motion;       // 0xD0, the one in use
	Motion *  motions[2];   // 0xD4
	Motion *  blend;        // 0xDC, between the two motions, made by NewAnimation
	float                 frame;        // 0xE0
	float                 blendStartFrame;     // of the first motion
	float                 blendWeight;     // 0 to 1
	D3DVECTOR             position;     // 0xEC
	float                 lift;     // of the model
	int                   angles[3];    // 0xFC
	float                 scale[3];     // 0x108
	D3DVECTOR             previous;     // 0x114
	D3DVECTOR             lastPosition;
	D3DVECTOR             velocity;     // 0x12C
	float                 radius;       // 0x138
	int                   baseAngles[3]; // 0x13C
	int                   alpha;        // 0x148
	float                 matrix[16];   // 0x14C
	int                   visibility;    // an eMODELVISIBILITY
	float                 depth;
	CollisionQuery        query;        // 0x194
	SegmentHits                  contacts;
	ColliderSphere        collider;     // 0x1E8
	eACTID                parent;       // 0x200, the CStageHitObject that made this action

	CStageChildObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement);
	virtual ~CStageChildObject();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void InheritParentMotion();
	void SetParent(eACTID parent);
};

#endif
