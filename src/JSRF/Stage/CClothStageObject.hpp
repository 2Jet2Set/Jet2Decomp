/* JSRF Decompilation: JSRF/Stage/CClothStageObject.hpp
CClothStageObject (vtable 0x001CD730): a placed stage object with a model, the CClothGrid made for it and a
collision sphere.
*/

#ifndef CCLOTHSTAGEOBJECT_HPP
#define CCLOTHSTAGEOBJECT_HPP

#include "CShatteringStageObjects.hpp" // CModel, RotateCoord, GetModelVisibility
#include "CFallingStageObjects.hpp" // StageObjectPlacement, ColliderResult, CStageObjectManager
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery, CClothGrid
#include "../../MUSASHI/MMatrix.hpp"

// the callers pass 0 for unused
void GetRotationCoord(int * out, int unused);

void __fastcall vProd(D3DVECTOR * out, D3DVECTOR * v, float a);

// The record of the stage object file that the placement selects; the CClothGrid takes gravity to lastWind.
struct OneModelRecord {
	DWORD     unused_0x00;
	DWORD     modelKey;
	DWORD     unused_0x08;
	DWORD     unused_0x0C;
	DWORD     unused_0x10;
	float     radius;      // 0 or less for the model's
	D3DVECTOR modelOffset;      // from the placement
	float     angles[3];     // 0x24, in degrees
	float     gravity;
	float     velocityScale;
	float     anchorPull;
	float     wobbleStrength;
	float     windStrength;
	float     sphereHeight;      // of the collision sphere above the position
	float     firstWind[3];
	DWORD     unused_0x54;
	float     lastWind[3];
	DWORD     unused_0x64;
};

struct CClothStageObject : CActBase {
	enum {
		STATE_SET_UP,
		STATE_RUN,
		STATE_RUN_UNSEEN = 8,  // never set
		STATE_GONE       = 10
	};

	int                   unused_0x44;
	StageObjectPlacement placement;   // 0x48
	OneModelRecord      data;        // 0x70
	int                   regionHandle;
	float                 lightValue;
	int                   regionVisible;
	int                   visible;
	UINT                  fileIndex;   // 0xE8
	int                   unused_0xEC;
	CModel *   model;         // 0xF0
	CClothGrid *     cloth;             // 0xF4
	D3DVECTOR             position;    // 0xF8
	int                   angles[3];   // 0x104
	float                 scale[3];    // 0x110
	D3DVECTOR             spherePosition;
	D3DVECTOR             homePosition;
	D3DVECTOR             velocity;    // 0x134
	int                   alpha;       // 0x140
	BYTE                  pad_0x144[0x184 - 0x144];
	int                   visibility;   // an eMODELVISIBILITY
	float                 depth;   // depth from GetModelVisibility, becomes m_fZ
	int                   stateFrames;
	int                   state;       // 0x190
	float                 radius;      // 0x194
	ColliderSphereQuery   sphereQuery; // 0x198
	ColliderSphere        collider;    // 0x1BC

	CClothStageObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement);
	virtual ~CClothStageObject();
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
