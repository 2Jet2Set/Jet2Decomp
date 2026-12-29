/* JSRF Decompilation: JSRF/Stage/CFlyingModel.hpp
CFlyingModel (vtable 0x001D1D48): a model that flies off from the player's attach point 3. A type has its own
table of states.
*/

#ifndef CFLYINGMODEL_HPP
#define CFLYINGMODEL_HPP

#include <string.h>
#include "../Menu/CClearScreen.hpp"   // CMissionWindow, and CCaption.hpp (CModel)
#include "../Hud/CPlayerBubble.hpp"

float __fastcall Sin(int x);
float __fastcall Cos(int x);
void  __fastcall vNegate(D3DVECTOR * out, D3DVECTOR * v);
void  __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
int   rint(float x);

#include "../../MUSASHI/CurveBase.hpp"
#include "../../MUSASHI/MMatrix.hpp"

int GetModelVisibility(struct CModel * model, float * out);

// One control point of the curve
struct CurvePoint {
	float x;
	float y;
	float z;
	float unused_0x0C;
};

// The offsets of the curve by the number of cameras and the player, 8 floats each
extern float g_curveOffsets[][8];

struct CFlyingModel : CActBase {
	enum {
		STATE_START,
		STATE_COUNT_DOWN,   // to the throw, of type 1
		STATE_FLY      = 3,
		STATE_FADE_OUT = 5, // never set
		STATE_FINISH
	};

	int              type;          // 0x44, 0 curve, 1 fall
	int              state;         // 0x48
	UINT             counter;       // 0x4C
	UINT             flags;         // 0x50, 0x80000000 once the model is placed
	int              inView;        // 0x54, set when drawn in view, cleared by Exec1; type 1 ends without it
	CModel *       model;           // 0x58, FileGet(eFILETYPE_MISC, 0, 1, n)
	Motion *   animation;      // the motion of the model
	float            animFrame;      // and its frame
	CModel *       model2;          // 0x64, kind 4 only
	DWORD            unused_0x68;
	DWORD            unused_0x6C;
	D3DVECTOR        offset;        // 0x70, type 0: (-32, 24, 0)
	int              angle;         // 0x7C, turned by speed per frame
	float            throwAngle;    // 0x80, of the throw, in degrees
	int              speed;         // 0x84, 0x1555
	ICurve *  curve;         // 0x88, of type 0, through points
	CurvePoint *   points;        // 0x8C, of type 0, four
	float            t;             // 0x90, parameter on the curve
	D3DVECTOR        position;      // 0x94, type 1: starts at the player's attach point 3
	int              rotation[3];   // 0xA0
	float            scale[3];      // 0xAC
	D3DVECTOR        lastPosition;            // type 1: copy of position
	D3DVECTOR        launchPosition;
	D3DVECTOR        velocity;      // 0xD0, type 1
	float            matrix[16];    // 0xDC
	float            radius;        // 0x11C, of the model's bounding sphere
	float            alpha;         // 0x120
	int              unused_0x124;
	float            depth;         // 0x128, GetModelVisibility: becomes m_fZ
	int              unused_0x12C;
	int              player;        // 0x130, CMissionWindow::GetViewportIndex of the owner
	eACTID           ownerId;       // 0x134
	BYTE             pad_0x138[0x18C - 0x138];
	void *           buffer;        // 0x18C, freed by the destructor
	DWORD            unused_0x190[5]; // 0x190

	CFlyingModel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int type, int modelKind, float throwAngle);
	virtual ~CFlyingModel();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);

	// what the two tables of states hold where there is nothing to do

	void Nop0Arg() {}
	void AllocCurvePoints();
	void LaunchFromPlayer();
	void MoveAlongCurve();
	void UpdateLaunch();
	void EndWhenOutOfView();
	void DrawOnCurve(unsigned phase);
	void DrawLaunch(unsigned phase);
};

typedef void (CFlyingModel::*FlyingModelState)();
typedef void (CFlyingModel::*FlyingModelDraw)(unsigned);

#endif
