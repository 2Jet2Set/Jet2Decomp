/* JSRF Decompilation: JSRF/Stage/CStageHitObject.hpp
CStageHitObject (vtable 0x001CD998): a placed stage object with a sphere or a box that falls when it is
touched, comes to rest, plays a motion and fades out. It may show a second model once it was hit, and makes
the children that its record lists.
*/

#ifndef CSTAGEHITOBJECT_HPP
#define CSTAGEHITOBJECT_HPP

#include "CMotionStageObject.hpp" // NewAnimation, PoseTreeBlend, CharacterHitFromContacts, Motion, StageObjectPlacement
#include "CShatteringStageObjects.hpp" // CModel, CollisionPlane, GetModelVisibility, DepthFade, PickContact
#include "../Actor/TrackCarGroup.hpp" // ColliderBox, ColliderBoxPart
#include "CSysTagManager.hpp" // CStageObjectManager
#include "../../MUSASHI/MMatrix.hpp"

// The record of the stage object file that the placement selects
struct StageHitRecord {
	UINT      flags;          // 0x00
	int       modelKey;       // 0x04
	int       model2Key;      // 0x08, the model shown after a hit, -1 for none
	int       motionKey;      // 0x0C, -1 for none
	int       motion2Key;     // 0x10, -1 for none
	int       boxKey;         // 0x14, the corners of a box collider, -1 for a sphere
	float     gravity;        // 0x18
	float     friction;       // 0x1C, the part of the speed that is lost at a contact
	float     spinSpeedZ;       // below this speed along z the object settles its first turn
	float     spinSpeedX;       // the same along x
	float     turn[3];        // 0x28, in degrees
	float     rest[3];        // 0x34, in degrees, what the three axes turn back to
	D3DVECTOR corners[8];     // 0x40, the model's box (the object's depth is taken from them)
	int       children[16];  // 0xA0, placement ids of the objects this one makes, -1 for none
	D3DVECTOR offset;         // 0xE0
	int       soundCue;       // 0xEC, -1 for none
};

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
	int                   regionVisible; // 0x4C
	int                   inView;      // was drawn in view in this frame
	int                   visible;       // 0x54
	int                   region;         // 0x58
	float                 lightValue;    // 0x5C, from GetLightValue
	UINT                  fileIndex;     // 0x60
	int                   soundHandle;
	CModel *   model;           // 0x68
	CModel *   model2;          // 0x6C, shown after the hit
	CModel *   shown;           // 0x70, the one in use
	DWORD                 unused_0x74;
	int                   unused_0x78;
	Motion *  motion;        // 0x7C, the one in use
	Motion *  motions[2];    // 0x80
	Motion *  blend;         // 0x88, between the two motions, made by NewAnimation
	float                 frame;         // 0x8C
	float                 blendStartFrame;      // of the first motion
	float                 blendWeight;      // 0 to 1
	eACTID                childActions[16]; // 0x98, the actions made for the children
	int                   childCount;    // 0xD8
	float                 radius;        // 0xDC
	int                   alpha;         // 0xE0
	float                 matrix[16];    // 0xE4
	int                   visibility;    // 0x124, an eMODELVISIBILITY
	float                 depth;         // 0x128, from GetModelVisibility, becomes m_fZ
	DWORD                 unused_0x12C;
	CollisionQuery        query;         // 0x130
	SegmentHits                  contacts;
	ColliderSphereQuery   sphereQuery;   // 0x184
	ColliderSphere        collider;      // 0x1A8
	ColliderBoxPart * boxTemplate;   // 0x1C0
	ColliderBoxQuery   boxQuery;      // 0x1C4
	ColliderBox       box;           // 0x1E8
	StageObjectPlacement placement;     // 0x200
	StageHitRecord      data;          // 0x228
	UINT                  flags;         // 0x318
	D3DVECTOR             position;      // 0x31C
	float                 lift;     // of the model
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
