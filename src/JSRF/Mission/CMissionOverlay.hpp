/* Canonical declarations of the mission manager drawing child and its shared types. */
#ifndef MISSION_MANAGER_CHILD_0X1163_HPP
#define MISSION_MANAGER_CHILD_0X1163_HPP

#include "../Event/Action.hpp"

enum eOVERLAY {
	eOVERLAY_COUNTDOWN       = 0,
	eOVERLAY_CHARACTERSELECT = 1,
	eOVERLAY_ROBOYMENU       = 2
};

// One of the pads the players have to confirm with (8 of them, 0x10 bytes)
struct PadSlot {
	eACTID key;     // 0x00, -1 when free
	eACTID actId;   // 0x04, the action it made, -1 when none
	int    set;     // 0x08, 1 once confirmed
	DWORD  unused_0x0C;
};

// An object of the pause map (0x10 bytes)
struct OverlayMapObject {
	UINT      kind;
	D3DVECTOR position;
};

// The drawing child of the mission manager (id 0x1163)
struct CMissionOverlay : CDrawBase {
	int            padsReset;        // 1 after the pads were reset
	int            allConfirmed;        // set when every player confirmed, cleared when a pad is pressed
	UINT           count;           // 0xA0, entries of slots in use
	PadSlot   slots[8];        // 0xA4
	eACTID         children[5];     // 0x124, the ids of the objects it made (kinds 0x80000000, 0x40000000, ?, 2, the messages)
	UINT           flags;           // 0x138, the kinds that are on (SetObjectFlags)
	DWORD          unused_0x13C;
	DWORD          unused_0x140;
	UINT           choiceFlags;       // bit 31 set by SetChoicesOpen while the screen with the five choices is open
	DWORD          missionStartWindowClosed; // read by IsMissionStartWindowClosed
	OverlayMapObject  mapObjects[192]; // 0x14C, added by AddMapObject
	UINT           mapObjectCnt;    // 0xD4C

	CMissionOverlay(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);   // 0x000FF230
	virtual ~CMissionOverlay();                                              // 0x000FEC60, scalar deleting destructor 0x000FF370
	virtual void Exec0Default();                                                        // 0x000FECC0
	virtual void Exec1Default();                                                        // 0x000FEDB0
	virtual void DrawListDefault(unsigned pass);                                     // 0x000FEDC0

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
