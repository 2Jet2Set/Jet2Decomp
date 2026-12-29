/* JSRF Decompilation: JSRF/Stage/CFadingModel.hpp
CFadingModel (vtable 0x001CDDE0), a model that plays an animation with its sounds and fades out, and
CKigurumiPiece (vtable 0x001CDE20), a knocked off piece of a costume that bounces off the stage.
*/

#ifndef CFADINGMODEL_HPP
#define CFADINGMODEL_HPP

#include "../Effect/CLensFlare.hpp" // CModel, CollisionQuery, AABB
#include "CSysTagManager.hpp" // CEffectManager
#include "../Player/PlayerHelpers.hpp" // vDiff, vNormalizedEx, vDot, vAdd
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

void __fastcall vAddProd(D3DVECTOR * u, D3DVECTOR * v, float a);
void __fastcall vMultNorm(D3DVECTOR * out, D3DVECTOR * v, float a);

// By the kind of a CFadingModel
extern int g_fadingModelEffects[6];  // an eEFFECT
extern int g_fadingModelAnimations[6];  // its number in the file
extern int g_fadingModelModels[6];  // its number in the file
extern int g_fadingModelFiles[6];  // the number of the file of type eFILETYPE_ENEMY

enum eFADINGMODEL {
	eFADINGMODEL_ARMOUR,
	eFADINGMODEL_BENZ,
	eFADINGMODEL_HARRIER,
	eFADINGMODEL_HELI,
	eFADINGMODEL_NOISETANK,
	eFADINGMODEL_PATCAR
};

struct CFadingModel : CActBase {
	CModel * model;          // 0x44
	Motion *    animation;    // 0x48
	float      frame;        // 0x4C, in the animation
	float      fade;         // 0x50
	float      matrix[16];   // 0x54, the current matrix when it was made
	UINT       kind;         // 0x94
	int        handles[4];   // 0x98, the effects that follow the model

	CFadingModel(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, UINT kind);
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
};

struct CKigurumiPiece : CActBase {
	D3DVECTOR      position;   // 0x44
	D3DVECTOR      direction;   // 0x50
	int            spin;         // 0x5C, angles for the draw
	int            heading;         // 0x60
	int            tilt;         // 0x64
	float          speed;      // 0x68
	float          verticalSpeed; // 0x6C
	float          life;       // 0x70
	int            bounced;   // 0x74
	CModel *     model;     // 0x78
	CollisionQuery query;      // 0x7C

	CKigurumiPiece(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction, int heading);
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void BounceOff(void * hit, BOOL stage);
};

void SpawnFadingModel(UINT kind);
void SpawnKigurumiPiece(int kind, D3DVECTOR * position, D3DVECTOR * direction, int heading);

#endif
