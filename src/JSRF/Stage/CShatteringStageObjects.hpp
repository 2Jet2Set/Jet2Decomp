/* JSRF Decompilation: JSRF/Stage/CShatteringStageObjects.hpp
CShatteringStageObjects (vtable 0x001CD658): a set of placed stage objects that fly off when they are hit and
break, with an effect and a sound, at their first contact with the stage.
*/

#ifndef CSHATTERINGSTAGEOBJECTS_HPP
#define CSHATTERINGSTAGEOBJECTS_HPP

#include "CFallingStageObjects.hpp" // CFallingStageObjects, FallingObject
#include "../Mission/RacePathManager.hpp" // TrianglePlane
#include "../Player/PlayerHelpers.hpp"
#include "../../MUSASHI/MMatrix.hpp"

#include "../../MUSASHI/CollisionPlane.hpp"




int GetModelVisibility(struct CModel * model, float * out);
float DepthFade(float value);
int   PickContact(SegmentHits * query, void * * out);
int   AddTurn(int angle, int delta);
int   PlayObjectSound(UINT fileIndex, int soundSet, int offset, D3DVECTOR * position, int previous);

// The record of the stage object file that the placement of an object selects
struct ShatteringObjectRecord {
	DWORD     modelKey;
	int       impactEffect;           // an eEFFECT
	int       trailEffect;           // an eEFFECT, -1 for none
	int       soundCue;           // -1 for none
	DWORD     unused_0x10;
	float     gravity;
	DWORD     unused_0x18;
	UINT      flags;              // 0x1C
	D3DVECTOR trailOffset;              // on the object
	float     radius;           // 0 to take the model's
};

struct ShatteringObject {
	UINT                  flags;          // 0x00
	int                   fallFrames;       // in STATE_FALL
	int                   state;          // 0x08
	int                   regionVisible;
	int                   inView;
	StageObjectPlacement placement;      // 0x14
	ShatteringObjectRecord         data; // 0x3C
	int                   regionHandle;
	float                 lightValue;
	CModel * model;       // 0x74
	int                   impactEffectHandle;
	int                   trailEffectHandle;
	UINT                  fileIndex;      // 0x80
	int                   soundHandle;
	D3DVECTOR             position;       // 0x88
	int                   angles[3];      // 0x94
	float                 scale[3];       // 0xA0
	D3DVECTOR             previous;       // 0xAC
	D3DVECTOR             lastPosition;
	D3DVECTOR             velocity;       // 0xC4
	D3DVECTOR             trailDirection;
	float                 radius;         // 0xDC
	int                   alpha;          // 0xE0
	D3DMATRIX             matrix;     // 0xE4
	int                   visibility;
	float                 depth;
	CollisionQuery        query;          // 0x12C
	SegmentHits                  traceHits;
	ColliderSphereQuery   sphereQuery;    // 0x180
	ColliderSphere        collider;       // 0x1A4
};

struct CShatteringStageObjects : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_FALL = 3,
		STATE_GONE
	};

	// Bits of flags
	enum {
		FLAG_BROKEN = 0x80000000 // which nothing reads
	};

	// Bits of the record's flags
	enum {
		RECORD_AT_ONCE = 0x80000000 // breaks at the first touch, without a fall
	};

	ShatteringObject * objects; // 0x44
	UINT           count;   // 0x48

	CShatteringStageObjects(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placements, UINT count);
	virtual ~CShatteringStageObjects();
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
