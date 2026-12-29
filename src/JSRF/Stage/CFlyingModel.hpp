/* JSRF Decompilation: JSRF/Stage/CFlyingModel.hpp
Declarations for the object at 0x00100F40 (see CFlyingModel.cpp): the action
CFlyingModel (vtable 0x001D1D48, 16 slots), a model that is thrown from the player's attach point 3 (type 0: it flies along a curve across the screen; type
1: it is placed there and falls). The constructor makes the model of a
kind (1-4) from the game files (type MISC) and starts the state function of
the type.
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

void * __stdcall AllocAligned16(UINT size);
void   __stdcall FreeAligned16(void * block);
int TestModelVisible(struct CModel * model, float * out);

// One control point of the curve (16 bytes)
struct CurvePoint {
	float x;
	float y;
	float z;
	float unused_0x0C;
};

// The offsets of the curve by the number of cameras and the player, 8 floats (32 bytes) each
extern float g_curveOffsets[][8];

struct CFlyingModel : CActBase {
	int              type;          // 0x44, constructor argument 5: 0 curve, 1 fall
	int              state;         // 0x48, 0 starts, 3 runs, 5 fades out, 6 deletes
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
	float            throwAngle;    // 0x80, constructor argument 7: the angle of the throw, in degrees
	int              speed;         // 0x84, 0x1555
	ICurve *  curve;         // 0x88, type 0: four points at points
	CurvePoint *   points;        // 0x8C, type 0: 0x40 bytes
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
	float            depth;         // 0x128, TestModelVisible: becomes m_fZ
	int              unused_0x12C;
	int              player;        // 0x130, CMissionWindow::GetViewportIndex of the owner
	eACTID           ownerId;       // 0x134, constructor argument 4
	BYTE             pad_0x138[0x18C - 0x138];
	void *           buffer;        // 0x18C, freed by the destructor
	DWORD            unused_0x190[5]; // 0x190

	CFlyingModel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int type, int modelKind, float throwAngle);   // 0x00100F40
	virtual ~CFlyingModel();                                       // 0x00101100, scalar deleting destructor 0x00101BC0
	virtual void Exec0Default();                                   // 0x00101180
	virtual void Exec1Default();                                   // 0x00101190
	virtual void DrawListDefault(unsigned phase);                // 0x001011A0

	// The base bodies do nothing in the other states; the slots 4-15 are not overridden

	void Nop0Arg() {}     // Exec1 of type 0 (folded with 0x00011C90)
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
