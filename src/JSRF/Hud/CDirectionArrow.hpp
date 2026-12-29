/* JSRF Decompilation: JSRF/Hud/CDirectionArrow.hpp
CDirectionArrow, an arrow in the upper middle of the screen that points from the player to an exit or to
the current flag, with a caption (CCaption).
*/

#ifndef CDIRECTIONARROW_HPP
#define CDIRECTIONARROW_HPP

#include "../Menu/CClearScreen.hpp"   // CMissionWindow, CCaption (CCaption.hpp), CharacterGridMenu.hpp
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/MMath.hpp"

int  __cdecl CurrentFlagPosition(D3DVECTOR * out);
float __fastcall vNorm(D3DVECTOR * v);
int  __cdecl ATan(float x, float y);

struct CDirectionArrow : CActBase {
	enum {
		STATE_SET_UP,
		STATE_FADE_IN,
		STATE_SHOWN,
		STATE_FADE_OUT,
		STATE_GIVE_WAY,        // to the name of an exit
		STATE_AWAY,
		STATE_COME_BACK,
		STATE_WAIT_FOR_CAPTION
	};

	enum {
		MODE_EXIT, // points at the given target
		MODE_FLAG  // at the current flag, up and down too
	};

	UINT              unused_0x44;    // 0
	D3DVECTOR         origin;         // 0x48
	eACTID            ownerId;        // 0x54, a CMissionWindow
	int               mode;           // 0x58
	UINT              captionKind;    // 0x5C, eCAPTION, for an exit
	D3DVECTOR         target;         // 0x60, for a flag from CurrentFlagPosition
	D3DVECTOR         targetCopy;     // 0x6C
	int               angleX;         // 0x78
	int               angleY;         // 0x7C
	DWORD             unused_0x80[7];  // 0x80-0x98, 0
	CModel *  sprite;           // 0x9C
	float             alpha;          // 0xA0
	int               state;          // 0xA4
	DWORD             unused_0xA8;    // 0
	eACTID            captionId;      // 0xAC, the CCaption it made
	int               captionDone;    // 0xB0, set by the caption when it ends

	CDirectionArrow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int mode, UINT captionKind, D3DVECTOR * target);
	virtual ~CDirectionArrow();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0UncoveredPause()   { Exec0Default(); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void PointAtTarget();
	void StartFadeOut();
};

#endif
