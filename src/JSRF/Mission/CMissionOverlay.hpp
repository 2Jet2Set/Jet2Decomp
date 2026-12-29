/* JSRF Decompilation: JSRF/Mission/CMissionOverlay.hpp
CMissionOverlay (vtable 0x001D1C30), what all players see together: the clocks, the rows of markers, the clear
screen and the menus over the whole screen. It also keeps which pads have confirmed.
*/
#ifndef MISSION_MANAGER_CHILD_0X1163_HPP
#define MISSION_MANAGER_CHILD_0X1163_HPP

#include "../Event/Action.hpp"

enum eOVERLAY {
	eOVERLAY_COUNTDOWN       = 0,
	eOVERLAY_CHARACTERSELECT = 1,
	eOVERLAY_ROBOYMENU       = 2
};

// One of the pads the players have to confirm with
struct PadSlot {
	eACTID key;     // 0x00, -1 when free
	eACTID actId;   // 0x04, the action it made, -1 for none
	int    set;     // 0x08, 1: has confirmed
	DWORD  unused_0x0C;
};

// An object of the pause map
struct OverlayMapObject {
	UINT      kind;
	D3DVECTOR position;
};

// The objects of the overlay (CMissionOverlay::SetObjects and flags; MissionBin::missionFlags[1])
enum eOVERLAYOBJECT {
	eOVERLAYOBJECT_WINDOWS        = 1 <<  0,   // ClearWindows, only when deleting
	eOVERLAYOBJECT_BALLMARKER     = 1 <<  1,
	eOVERLAYOBJECT_CANCEL         = 1 << 18,   // the players may take their choice back
	eOVERLAYOBJECT_RACEMARKERS1   = 1 << 19,   // one of the three rows of markers, whichever of its bits is set
	eOVERLAYOBJECT_LAPMARKERS1    = 1 << 20,
	eOVERLAYOBJECT_BADGES1        = 1 << 21,
	eOVERLAYOBJECT_BADGES2        = 1 << 22,
	eOVERLAYOBJECT_RACEMARKERS2   = 1 << 23,
	eOVERLAYOBJECT_LAPMARKERS2    = 1 << 24,
	eOVERLAYOBJECT_BADGES3        = 1 << 25,
	eOVERLAYOBJECT_BADGES4        = 1 << 26,
	eOVERLAYOBJECT_PAUSEUNCOVERED = 1 << 27,   // the pause menus: SetPauseMenuFlag
	eOVERLAYOBJECT_PAUSEMISSION   = 1 << 28,
	eOVERLAYOBJECT_PAUSECITY      = 1 << 29,
	eOVERLAYOBJECT_BLUECLOCK      = 1 << 30,
	eOVERLAYOBJECT_CLOCK          = 1 << 31,   // red in the last 30 seconds
	eOVERLAYOBJECT_RACEMARKERS    = eOVERLAYOBJECT_RACEMARKERS1 | eOVERLAYOBJECT_RACEMARKERS2,
	eOVERLAYOBJECT_LAPMARKERS     = eOVERLAYOBJECT_LAPMARKERS1 | eOVERLAYOBJECT_LAPMARKERS2,
	eOVERLAYOBJECT_BADGES         = eOVERLAYOBJECT_BADGES1 | eOVERLAYOBJECT_BADGES2 | eOVERLAYOBJECT_BADGES3 | eOVERLAYOBJECT_BADGES4,
	eOVERLAYOBJECT_PAUSEMENUS     = eOVERLAYOBJECT_PAUSEUNCOVERED | eOVERLAYOBJECT_PAUSEMISSION | eOVERLAYOBJECT_PAUSECITY,
	eOVERLAYOBJECT_CLOCKS         = eOVERLAYOBJECT_BLUECLOCK | eOVERLAYOBJECT_CLOCK,
	eOVERLAYOBJECT_ALLBUTBALL     = eOVERLAYOBJECT_WINDOWS | eOVERLAYOBJECT_RACEMARKERS | eOVERLAYOBJECT_LAPMARKERS |
	                                eOVERLAYOBJECT_BADGES | eOVERLAYOBJECT_PAUSEMENUS | eOVERLAYOBJECT_CLOCKS
};

// The action eACTID_MISSIONOVERLAY
struct CMissionOverlay : CDrawBase {
	// choiceFlags
	enum {
		CHOICE_OPEN = 1 << 31 // the players still choose
	};

	int            padsReset;        // the pads were reset
	int            allConfirmed;        // TRUE once every player has confirmed, until a pad is pressed again
	UINT           count;           // 0xA0, of the slots in use
	PadSlot   slots[8];        // 0xA4
	eACTID         children[5];     // 0x124, two clocks, the clear screen, the ball marker, the row of markers
	UINT           flags;           // 0x138, eOVERLAYOBJECT, those that are on
	DWORD          unused_0x13C;
	DWORD          unused_0x140;
	UINT           choiceFlags;       // CHOICE_*
	DWORD          missionStartWindowClosed;
	OverlayMapObject  mapObjects[192]; // 0x14C
	UINT           mapObjectCnt;    // 0xD4C

	CMissionOverlay(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CMissionOverlay();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned pass);

	void DrawListEvent         (unsigned pass) { DrawListDefault(pass); }
	void DrawListCoveredPause  (unsigned pass) { DrawListDefault(pass); }
	void DrawListFreezeCam     (unsigned pass) { DrawListDefault(pass); }
	void DrawListUncoveredPause(unsigned pass);

	void ShowOverlay(eOVERLAY Type, UINT unused1, UINT unused2, int unused3);
	void CloseClearScreen(int keep);
	void SetPadAction(eACTID action, int pad);
	void ConfirmPad(eACTID actId, int pad);
	void SetChoicesOpen(int open);
	void AddMapObject(UINT kind, D3DVECTOR * position);
	void SetVersusGlobals();
	void SetObjects(int kinds, DWORD unused, int make);
	void ClearObjectsIfReady();
	void SetObjectFlags(UINT kinds, int on);
};

#endif
