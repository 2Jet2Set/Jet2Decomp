/* JSRF Decompilation: JSRF/Stage/CStageParentObject.hpp
CStageParentObject (vtable 0x001CD7B0): a placed stage object with a model that places the objects of its
record's list, of the kinds 0, 2 and 7, relative to itself.
*/

#ifndef CSTAGEPARENTOBJECT_HPP
#define CSTAGEPARENTOBJECT_HPP

#include "CClothStageObject.hpp" // GetRotationCoord, CModel, StageObjectPlacement
#include "CTumblingStageObjects.hpp" // CTumblingStageObjects, StageObjectSpawn, MakeStageObjects, g_stageObjectRng
#include "../Player/PlayerHelpers.hpp" // vNorm
#include "../Actor/CBouncingStageObjects.hpp" // CBouncingStageObjects, the kind 7 action
#include "../../MUSASHI/MMatrix.hpp"

// The record of the stage object file that the placement selects
struct ParentRecord {
	DWORD     unused_0x00;
	DWORD     modelKey;
	DWORD     entriesKey;   // of the ChildEntry list
	UINT      entryCount;
	D3DVECTOR offset;   // from the placement
	D3DVECTOR childOffset;   // of the listed objects, z negated
	float     angles[3];  // 0x28, of the listed objects in degrees, x and y negated
	int       boxKey;   // -1 for none
	int       soundCue;
	DWORD     unused_0x3C;
};

struct ChildEntry {
	UINT      kind;       // 0x00, 0, 2 or 7 (the kind of MakeStageObjects)
	UINT      id;         // 0x04, becomes the placement id
	D3DVECTOR offset;     // 0x08 (z negated)
	float     angles[3];  // 0x14, in degrees (x and y negated)
};

struct CStageParentObject : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_GONE = 10
	};

	int                   unused_0x44;
	int                   stateFrames;
	int                   state;        // 0x4C
	StageObjectPlacement placement;    // 0x50
	ParentRecord      data;         // 0x78
	int                   regionHandle;
	float                 lightValue;
	int                   regionVisible;
	int                   visible;
	UINT                  fileIndex;    // 0xC8
	int                   soundHandle;
	CModel *   model;          // 0xD0
	D3DVECTOR             position;     // 0xD4
	int                   angles[3];    // 0xE0
	float                 scale[3];     // 0xEC
	D3DVECTOR             sphereCenter;
	D3DVECTOR             homePosition;
	D3DVECTOR             velocity;     // 0x110
	ChildEntry *   entries;      // 0x11C
	DWORD *               madeActionIDs;          // three, never filled in
	eACTID                actIDs0;      // 0x124, the kind 0 objects
	UINT                  count0;       // 0x128
	eACTID                actIDs2;      // 0x12C, the kind 2 objects
	UINT                  count2;       // 0x130
	eACTID                actIDs7;      // 0x134, the kind 7 objects
	UINT                  count7;       // 0x138
	float                 radius;       // 0x13C
	int                   alpha;        // 0x140
	float                 matrix[16];   // 0x144
	int                   visibility;    // an eMODELVISIBILITY
	float                 depth;    // depth from GetModelVisibility, becomes m_fZ
	int                   unused_0x18C;
	ColliderBoxPart * boxTemplate;   // the box the collider follows
	ColliderBoxQuery      boxQuery;     // 0x194
	ColliderBox      boxCollider;    // 0x1B8
	ColliderSphereQuery   sphereQuery;  // 0x1D0
	ColliderSphere        collider;     // 0x1F4

	CStageParentObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement);
	virtual ~CStageParentObject();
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
