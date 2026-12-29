/* JSRF Decompilation: JSRF/Stage/CShatteringStageObjects.hpp
Declarations for the object at 0x000AA180 (see CShatteringStageObjects.cpp): the set
CShatteringStageObjects (vtable 0x001CD658) of placed stage objects that rest until
they are hit, fly off and end with an effect and a sound at the first contact with
the stage.
*/

#ifndef CSHATTERINGSTAGEOBJECTS_HPP
#define CSHATTERINGSTAGEOBJECTS_HPP

#include "CFallingStageObjects.hpp" // CFallingStageObjects, FallingObject
#include "../Mission/RacePathManager.hpp" // TrianglePlane
#include "../Player/PlayerHelpers.hpp" // vNorm, vDot
#include "../../MUSASHI/MMatrix.hpp"

#include "../../MUSASHI/CollisionPlane.hpp"




// Helpers of the stage object actions (cdecl unless noted)
int GetModelVisibility(struct CModel * model, float * out);
float DepthFade(float value);
int   PickContact(SegmentHits * query, void * * out);
int   AddTurn(int angle, int delta);
int   PlayObjectSound(UINT fileIndex, int soundSet, int offset, D3DVECTOR * position, int previous);

// Record of the stage object file (FileGet type 6, kind 5, entry 1, 0x30 bytes)
// of one object of  CShatteringStageObjects
struct ShatteringObjectRecord {
	DWORD     modelKey;           // key of the model (FileGet kind 2)
	int       impactEffect;           // kind of the effect at the end, for CEffectManager
	int       trailEffect;           // kind of the effect in flight, -1 for none
	int       soundCue;           // -1 for none
	DWORD     unused_0x10;
	float     gravity;           // gravity
	DWORD     unused_0x18;
	UINT      flags;              // 0x1C, bit 31 ends the object on its first contact
	D3DVECTOR trailOffset;              // place of the effect on the object
	float     radius;           // radius, or 0 to take the model's
};

// One object of CShatteringStageObjects (0x1BC bytes)
struct ShatteringObject {
	UINT                  flags;          // 0x00
	int                   fallFrames;       // frames in state 3
	int                   state;          // 0x08
	int                   regionVisible;
	int                   inView;
	StageObjectPlacement placement;      // 0x14
	ShatteringObjectRecord         data; // 0x3C
	int                   regionHandle;       // handle from CStageRegions::FindRegion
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
	float                 matrix[16];     // 0xE4
	int                   visibility;
	float                 depth;
	CollisionQuery        query;          // 0x12C
	SegmentHits                  traceHits;
	ColliderSphereQuery   sphereQuery;    // 0x180
	ColliderSphere        collider;       // 0x1A4
};

// The action with vtable 0x001CD658: a set of placed stage objects that
// stage objects of CFallingStageObjects and fade out
struct CShatteringStageObjects : CActBase {
	ShatteringObject * objects; // 0x44
	UINT           count;   // 0x48

	CShatteringStageObjects(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placements, UINT count);
	virtual ~CShatteringStageObjects();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();                             // inline, folded into 0x000AECC0
	virtual void Exec1Event();                             // inline, folded into 0x000AEE80
	virtual void DrawListEvent(unsigned phase);          // inline, folded into 0x000AE660
	virtual void DrawListFreezeCam(unsigned phase);      // inline, folded into 0x000B3DE0
	virtual void DrawListUncoveredPause(unsigned phase); // inline, folded into 0x000B3DE0
};

#endif
