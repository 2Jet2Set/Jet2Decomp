/* JSRF Decompilation: JSRF/Hud/CDirectionArrow.hpp
Declarations for the object at 0x001022C0 (see CDirectionArrow.cpp): the action
CDirectionArrow (vtable 0x001D1DD0, 16 slots), an arrow (a model of the game files, type SPRNORM) in the upper middle of the screen that points from the player to an exit (mode 0) or to the current flag (mode 1). It makes a caption (CCaption) and fades in and out with the state of its owner.
*/

#ifndef CDIRECTIONARROW_HPP
#define CDIRECTIONARROW_HPP

#include "../Menu/CClearScreen.hpp"   // CMissionWindow, CCaption (CCaption.hpp), CharacterGridMenu.hpp
extern D3DVECTOR g_spriteOrigin;
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/MMath.hpp"

int  __cdecl CurrentFlagPosition(D3DVECTOR * out);
float __fastcall vNorm(D3DVECTOR * v);
int  __cdecl ATan(float x, float y);

struct CDirectionArrow : CActBase {
	UINT              unused_0x44;    // 0
	D3DVECTOR         origin;         // 0x48, g_spriteOrigin
	eACTID            ownerId;        // 0x54, constructor argument 4: the window of the player (CMissionWindow)
	int               mode;           // 0x58, constructor argument 5: 0 points at the given target, 1 at the current flag, up and down too
	UINT              captionKind;    // 0x5C, constructor argument 6: the kind of the CCaption (mode 0)
	D3DVECTOR         target;         // 0x60, constructor argument 7, or CurrentFlagPosition in mode 1
	D3DVECTOR         targetCopy;     // 0x6C
	int               angleX;         // 0x78
	int               angleY;         // 0x7C
	DWORD             unused_0x80[7];  // 0x80-0x98, 0
	CModel *  sprite;           // 0x9C, FileGet(eFILETYPE_SPRNORM, 0, 1, 0x78 or 0x79)
	float             alpha;          // 0xA0
	int               state;          // 0xA4
	DWORD             unused_0xA8;    // 0
	eACTID            captionId;      // 0xAC, the CCaption it made
	int               captionDone;    // 0xB0, set by the caption when it ends

	CDirectionArrow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int mode, UINT captionKind, D3DVECTOR * target); // 0x001022C0
	virtual ~CDirectionArrow();                                   // 0x00102480, scalar deleting destructor 0x001026E0
	virtual void Exec0Default();                                   // 0x00102700
	virtual void DrawListDefault(unsigned phase);                // 0x00102490

	// Inline slots
	void Exec0UncoveredPause()   { Exec0Default(); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void PointAtTarget();
	void StartFadeOut();
};

#endif
