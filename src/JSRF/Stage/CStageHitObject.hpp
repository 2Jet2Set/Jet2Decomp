/* JSRF Decompilation: JSRF/Stage/CStageHitObject.hpp
Declarations for the object at 0x000B8230 (the action with vtable
0x001CD998, CStageHitObject): one placed stage object of kind 6 that a
CStageObjectSet makes for each of its children. A model (and a second model it
shows once it was hit) that sits at its placement until something touches it,
then falls, turns and comes to rest, plays a motion and fades out. It can
make further actions of its own (the ids in its record). The shape of
CMotionStageObject (CMotionStageObject) with a box collider as an alternative to the
sphere.
*/

#ifndef CSTAGEHITOBJECT_HPP
#define CSTAGEHITOBJECT_HPP

#include "CMotionStageObject.hpp" // NewAnimation, PoseTreeBlend, CharacterHitFromContacts, Motion, StageObjectPlacement
#include "CShatteringStageObjects.hpp" // CModel, CollisionPlane, GetModelVisibility, DepthFade, PickContact
#include "../Actor/TrackCarGroup.hpp" // ColliderBox, ColliderBoxPart
#include "CSysTagManager.hpp" // CStageObjectManager
#include "../../MUSASHI/MMatrix.hpp"

// Record of the stage object file (FileGet type 6, kind 5, 6) that the
// placement selects (0xF0 bytes)
struct StageHitRecord {
	UINT      flags;          // 0x00
	int       modelKey;       // 0x04, FileGet kind 2
	int       model2Key;      // 0x08, the model shown after a hit, -1 for none
	int       motionKey;      // 0x0C, FileGet kind 3, -1 for none
	int       motion2Key;     // 0x10, FileGet kind 3, -1 for none
	int       boxKey;         // 0x14, the corners of a box collider (FileGet kind 7), -1 for a sphere
	float     gravity;        // 0x18
	float     friction;       // 0x1C, fraction of the speed lost per contact
	float     spinSpeedZ;       // below this speed along z the object settles its first turn
	float     spinSpeedX;       // the same along x
	float     turn[3];        // 0x28, degrees
	float     rest[3];        // 0x34, the angle (degrees) the three axes turn back to
	D3DVECTOR corners[8];     // 0x40, the model's box (the object's depth is taken from them)
	int       children[16];  // 0xA0, ids of further stage objects this one makes, -1 for none
	D3DVECTOR offset;         // 0xE0
	int       soundCue;       // 0xEC, sound for PlayObjectSound, -1 for none
};

// The action with vtable 0x001CD998
struct CStageHitObject : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_FLY = 3,
		STATE_BLEND,       // into the second motion
		STATE_PLAY_SECOND,
		STATE_FADE_OUT,
		STATE_GONE
	};

	// Bits of flags
	enum {
		FLAG_GONE      = 0x10000000,
		FLAG_ON_STAGE  = 0x20000000, // touched the stage in this frame
		FLAG_ONE_MODEL = 0x40000000,
		FLAG_HIT       = 0x80000000
	};

	// Bits of the record's flags
	enum {
		RECORD_PASSES          = 0x400000,   // through the stage, and goes when out of sight
		RECORD_VANISHES        = 0x800000,   // when hit
		RECORD_NO_TURN         = 0x1000000,
		RECORD_NO_LIFT         = 0x4000000,
		RECORD_DEPTH_OF_CENTRE = 0x8000000,  // not of the nearest corner
		RECORD_NO_CULLING      = 0x10000000,
		RECORD_NO_FADE         = 0x20000000,
		RECORD_BLENDED         = 0x40000000,
		RECORD_FIXED           = 0x80000000
	};

	int                   stateFrames;
	int                   state;         // 0x48
	int                   regionVisible; // 0x4C, set by the draw list when its region is visible
	int                   inView;      // set when drawn in view this frame
	int                   visible;       // 0x54, set when visible
	int                   region;         // 0x58, handle from CStageRegions::FindRegion
	float                 lightValue;    // 0x5C, from GetLightValue
	UINT                  fileIndex;     // 0x60
	int                   soundHandle;      // last result of PlayObjectSound
	CModel *   model;           // 0x68
	CModel *   model2;          // 0x6C, shown after the hit
	CModel *   shown;           // 0x70, the one in use
	DWORD                 unused_0x74;
	int                   unused_0x78;
	Motion *  motion;        // 0x7C, the one in use
	Motion *  motions[2];    // 0x80
	Motion *  blend;         // 0x88, made by NewAnimation
	float                 frame;         // 0x8C
	float                 blendStartFrame;      // frame the blend started from
	float                 blendWeight;      // blend, 0 to 1
	eACTID                childActions[16]; // 0x98, the actions made for the children
	int                   childCount;    // 0xD8
	float                 radius;        // 0xDC
	int                   alpha;         // 0xE0
	float                 matrix[16];    // 0xE4
	int                   visibility;    // 0x124, result of GetModelVisibility
	float                 depth;         // 0x128, depth from GetModelVisibility, becomes m_fZ
	DWORD                 unused_0x12C;
	CollisionQuery        query;         // 0x130
	SegmentHits                  contacts;
	ColliderSphereQuery   sphereQuery;   // 0x184
	ColliderSphere        collider;      // 0x1A8
	ColliderBoxPart * boxTemplate;   // 0x1C0, FileGet kind 7
	ColliderBoxQuery   boxQuery;      // 0x1C4
	ColliderBox       box;           // 0x1E8
	StageObjectPlacement placement;     // 0x200
	StageHitRecord      data;          // 0x228
	UINT                  flags;         // 0x318
	D3DVECTOR             position;      // 0x31C
	float                 lift;     // how far the model is lifted
	int                   angles[3];     // 0x32C
	int                   baseAngles[3]; // 0x338
	float                 scale[3];      // 0x344
	D3DVECTOR             previous;      // 0x350
	D3DVECTOR             lastPosition;
	D3DVECTOR             velocity;      // 0x368

	CStageHitObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement);
	virtual ~CStageHitObject();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void UpdateKnocked();
	void UpdateFixed();
	void ResolveContact();
	void BreakOnContact();
};

#endif
