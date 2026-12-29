/* JSRF Decompilation: JSRF/Stage/CMotionStageObjects.hpp
CMotionStageObjects (vtable 0x001CD838): a set of placed stage objects, each with a model, motions and a
collision sphere or box.
*/

#ifndef CMOTIONSTAGEOBJECTS_HPP
#define CMOTIONSTAGEOBJECTS_HPP

#include "CStageParentObject.hpp" // ColliderBox, CModel, StageObjectPlacement, CStageObjectManager
#include "../Actor/CSwingDoors.hpp" // Motion
#include "../../MUSASHI/MMatrix.hpp"

// The record of the stage object file that the placement of an object selects
struct MotionSetRecord {
	UINT      flags;        // 0x00
	DWORD     modelKey;     // 0x04
	int       motionKey;    // 0x08
	float     radius;       // 0x0C, 0 to take the model's
	int       collisionKey; // 0x10, -1 for none
	int       boxKey;       // 0x14
	D3DVECTOR offset;       // 0x18, of the object from the placement
	float     angles[3];    // 0x24, in degrees
	DWORD     soundCue;
	int       motionKey2;   // 0x34, of the kinds with two
};

struct MotionStageEntry {
	enum {
		KIND_ONE_MOTION,
		KIND_TWO_MOTIONS,
		KIND_BY_SIDE      // one of two motions, by the side it is touched on
	};

	int                      active;       // 1 for an object of its own, 0 where a nested set took over
	UINT                     kind;           // 0x04, KIND_, from the flags of the record
	UINT                     stateFlags;
	StageObjectPlacement    placement;      // 0x0C
	MotionSetRecord         data;           // 0x34
	int                      regionHandle;
	float                    lightValue;
	int                      regionVisible;
	int                      visible;
	int                      inView;
	UINT                     fileIndex;      // 0x80
	int                      soundHandle;
	float                    frameStep;       // 0.5 for the models 0x812 and 0x813, else 1
	CModel *      model;            // 0x8C
	Motion *     activeMotion;       // the one in use
	Motion *     motion;         // 0x94
	float                    frame;          // 0x98
	Motion *     motion2;        // 0x9C
	float                    frame2;
	Motion *     blend;          // 0xA4, made by NewAnimation (KIND_TWO_MOTIONS)
	D3DVECTOR                position;       // 0xA8
	int                      angles[3];      // 0xB4
	float                    scale[3];       // 0xC0
	D3DVECTOR                sphereCenter;
	D3DVECTOR                homePosition;
	D3DVECTOR                velocity;       // 0xE4
	int                      turnAngle;
	int                      alpha;          // 0xF4
	float                    matrix[16];     // 0xF8
	int                      visibility;      // an eMODELVISIBILITY
	float                    depth;      // from GetModelVisibility, becomes m_fZ
	int                      stateFrames;
	int                      state;          // 0x144
	float                    radius;         // 0x148
	UINT                     railCount;
	UINT *                   rails;      // from MakeRail, for the model 0xC45 only
	ColliderSphereQuery      sphereQuery;    // 0x154
	ColliderSphere           collider;       // 0x178
	ColliderBoxPart *   boxTemplate;      // the box the collider follows
	ColliderBoxQuery      boxQuery;       // 0x194
	ColliderBox         boxCollider;    // 0x1B8
	CollisionTreeNode *                   collisionFile;
	ObjectCollisionNode *  collisionObject;
	ObjectCollisionEntry collisionEntry;
};

struct CMotionStageObjects : CActBase {
	enum {
		STATE_SET_UP,
		STATE_REST,
		STATE_PLAY = 3,
		STATE_FADE_OUT,    // and starts over
		STATE_WAIT_AT_END, // while somebody stands on it
		STATE_STAY_AT_END,
		STATE_STAY_TURNED, // until it is out of sight
		STATE_PLAY_BACK,
		STATE_GONE = 10
	};

	// Bits of stateFlags
	enum {
		FLAG_TOUCHED = 0x40000000
	};

	// Bits of the record's flags
	enum {
		RECORD_TWO_MOTIONS  = 0x1,        // added to one another
		RECORD_BY_SIDE      = 0x2,        // the second motion when touched on the other side
		RECORD_STAYS_TURNED = 0x80000,    // at the last frame, turned to who touched it
		RECORD_STAYS        = 0x100000,   // at the last frame
		RECORD_BOX          = 0x200000,   // the collider, a sphere without
		RECORD_BACK_FIRST   = 0x400000,   // not touched while it plays back
		RECORD_STOOD_ON     = 0x800000,   // starts when somebody stands on it, by a touch without
		RECORD_WAITS        = 0x1000000,  // at the last frame while somebody stands on it, then plays back
		RECORD_HOLDS        = 0x40000000, // the last frame
		RECORD_RESTS        = 0x80000000  // at the end; fades out with neither of the two
	};

	MotionStageEntry * objects; // 0x44
	UINT              count;   // 0x48

	CMotionStageObjects(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placements, UINT count);
	virtual ~CMotionStageObjects();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void DrawEntry(UINT index);
	void DrawTurnedEntry(UINT index);
	void PlaceEntry(UINT index);
	void PlaceTurnedEntry(UINT index);
	void RunMotion(UINT index);
	void StartOnTouch(UINT index);
	void RunTwoMotions(UINT index);
	void StartOnTouchBySide(UINT index);
	void Nop1Arg(unsigned unused);      // for the states with nothing to do
};

// The update functions of the three kinds; index is the number of the entry
typedef void (CMotionStageObjects::* MotionEntryUpdate)(UINT index);
extern MotionEntryUpdate g_firstUpdateMethods[3];
extern MotionEntryUpdate g_secondUpdateMethods[3];

// Whether a model has to be sorted; with bit 3 of the action's flags such an object
// becomes an action of its own.
int IsSortedModel(UINT modelKey);

Motion * NewAnimation(Motion * anim, UINT frames);
// Poses a model by the sum of two motions
void PoseTreeAdded(struct ModelMesh * root, struct Motion * dst, int frame, struct Motion * a, float timeA, struct Motion * b, float timeB);
void FreeAnimation(void * ptr);

#endif
