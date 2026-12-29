/* JSRF Decompilation: JSRF/Effect/RibbonTrail.hpp
What RibbonTrail.cpp needs; the class is in CRibbonTrail.hpp.
*/

#ifndef RIBBONTRAIL_HPP
#define RIBBONTRAIL_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp" // g_scratchPad
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>

#include "../../MUSASHI/CVertexBuffer.hpp"

// A vertex of the ribbon (0x18 bytes), two per point
struct TrailVertex {
	D3DVECTOR position;  // 0x00
	DWORD     colour;    // 0x0C
	float     v;         // 0x10, texture coordinate along the ribbon
	float     across;       // 0x14, texture coordinate across
};

// The ribbon in the view of one camera (0x14 bytes): a ring of positions from first to last
struct TrailEntry {
	eACTID      drawActID;  // 0x00, the camera
	UINT        first;      // 0x04, oldest point
	UINT        last;       // 0x08, newest point
	UINT        lastDrawn;  // 0x0C, the newest point that was set when the camera drew
	D3DVECTOR * points;     // 0x10, maxPoints of them
};

#include "CRibbonTrail.hpp"

void MakeRibbon(CActBase * lpParent, eACTID ActID, TrailParam * param);
void AddRibbonPoint(eACTID index);

float __fastcall vNormalizedEx(D3DVECTOR * out, D3DVECTOR * v);
void  __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
void  __fastcall vSum(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vVecProd(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vDiff(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vProd(D3DVECTOR * out, D3DVECTOR * v, float a);

extern BOOL g_lighting;
extern int g_texIndexPerStage[4];

#endif
