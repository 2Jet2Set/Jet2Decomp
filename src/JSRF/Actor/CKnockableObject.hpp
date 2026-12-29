/* JSRF Decompilation: JSRF/Actor/CKnockableObject.hpp
CKnockableObject (vtable 0x001CDBA0): a placed stage object with a model and one motion that is knocked away
when something hits it, slides, falls and comes to rest.
*/

#ifndef CKNOCKABLEOBJECT_HPP
#define CKNOCKABLEOBJECT_HPP

#include "../Stage/CMotionStageObject.hpp" // CharacterHitInfo, CharacterHitFromContacts, RotateVectorY, PoseTreeBlend, NewAnimation, FreeAnimation
#include "../Stage/StageObjectHelpers.hpp" // SetMeshPartColour
#include "../../MUSASHI/MMatrix.hpp"

void SetMeshPartColour(struct ModelMesh * mesh, DWORD materialData);

// The record of the stage object file that the placement selects
struct KnockableRecord {
	DWORD     modelKey;     // 0x00
	int       motionKey;    // 0x04, -1 for none
	int       effect;       // 0x08, for PlayObjectSound, -1 for none
	DWORD     unused_0x0C;
	float     liftScale;    // 0x10, of the lift of a strong hit
	float     speedScale;   // 0x14, of the speed after a hit
	UINT      flags;        // 0x18
	DWORD     unused_0x1C;
	DWORD     unused_0x20;
	DWORD     unused_0x24;
	float     radius;       // 0x28, of the collision sphere
	float     friction;     // 0x2C, the share of its speed that it loses in a frame
};

struct CKnockableObject : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_RISE = 3,
		STATE_FALL,
		STATE_START_OVER
	};

	// Bits of flags
	enum {
		FLAG_DROPS     = 0x10000000, // once it has been seen
		FLAG_BLENDS    = 0x20000000,
		FLAG_NO_MOTION = 0x40000000,
		FLAG_FALLEN    = 0x80000000  // which nothing reads
	};

	// Bits of the record's flags
	enum {
		RECORD_RANDOM_START = 0x80000000 // the frame of the motion, which it never blends
	};

	UINT                  flags;       // 0x44
	int                   slideFrames;    // in STATE_RISE
	int                   state;       // 0x4C
	int                   regionVisible;
	int                   visible;
	UINT                  fileIndex;   // 0x58
	StageObjectPlacement placement;   // 0x5C
	KnockableRecord      data;        // 0x84
	int                   region;
	float                 lightValue;     // from CStageRegions::GetLightValue
	CModel *   model;         // 0xBC
	Motion *  motion;      // 0xC0, the one in use
	Motion *  motionFile;  // 0xC4
	Motion *  blend;       // 0xC8, made by NewAnimation
	float                 frame;       // 0xCC
	float                 blendFrom;    // frame the blend started from
	float                 blendAmount;    // blend, 0 to 1
	BYTE                  pad_0xD8[0xE0 - 0xD8];
	D3DVECTOR             position;    // 0xE0
	int                   angles[3];   // 0xEC
	float                 scale[3];    // 0xF8
	D3DVECTOR             previous;    // 0x104
	D3DVECTOR             lastPosition;
	D3DVECTOR             velocity;    // 0x11C
	float                 radius;      // 0x128
	int                   alpha;       // 0x12C
	float                 matrix[16];  // 0x130
	int                   visibility;   // an eMODELVISIBILITY
	float                 depth;   // depth from GetModelVisibility, becomes m_fZ
	CollisionQuery        query;       // 0x178
	SegmentHits                  hits;
	ColliderSphereQuery   sphereQuery; // 0x1CC
	ColliderSphere        collider;    // 0x1F0

	CKnockableObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement);
	virtual ~CKnockableObject();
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
