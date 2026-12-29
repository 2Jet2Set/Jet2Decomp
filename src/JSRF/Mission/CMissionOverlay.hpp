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
	eACTID actId;   // 0x04, the action it made, -1 when none
	int    set;     // 0x08, 1 once confirmed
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
	eOVERLAYOBJECT_RACEMARKERS    = 0x880000,  // one of the three rows of markers, two bits or four for each
	eOVERLAYOBJECT_LAPMARKERS     = 0x1100000,
	eOVERLAYOBJECT_BADGES         = 0x6600000,
	eOVERLAYOBJECT_PAUSEUNCOVERED = 1 << 27,   // the pause menus: SetPauseMenuFlag
	eOVERLAYOBJECT_PAUSEMISSION   = 1 << 28,
	eOVERLAYOBJECT_PAUSECITY      = 1 << 29,
	eOVERLAYOBJECT_BLUECLOCK      = 1 << 30,
	eOVERLAYOBJECT_CLOCK          = 1 << 31    // red in the last 30 seconds
};

// The action eACTID_MISSIONOVERLAY
struct CMissionOverlay : CDrawBase {
	// choiceFlags
	enum {
		CHOICE_OPEN = 1 << 31 // the players still choose
	};

	int            padsReset;        // 1 after the pads were reset
	int            allConfirmed;        // set when every player confirmed, cleared when a pad is pressed
	UINT           count;           // 0xA0, entries of slots in use
	PadSlot   slots[8];        // 0xA4
	eACTID         children[5];     // 0x124, two clocks, the clear screen, the ball marker, the row of markers
	UINT           flags;           // 0x138, eOVERLAYOBJECT, those that are on
	DWORD          unused_0x13C;
	DWORD          unused_0x140;
	UINT           choiceFlags;       // bit 31 set by SetChoicesOpen while the screen with the five choices is open
	DWORD          missionStartWindowClosed; // read by IsMissionStartWindowClosed
	OverlayMapObject  mapObjects[192]; // 0x14C, added by AddMapObject
	UINT           mapObjectCnt;    // 0xD4C

	CMissionOverlay(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CMissionOverlay();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned pass);

	// Inline slots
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
