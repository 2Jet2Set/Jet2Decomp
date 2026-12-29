/* A line of text with two sprites at the bottom of the screen, made for a mission-manager window (vtable
0x001D24F0, CMissionEndLabel); it starts its timer again when the cursor of its parent moves. */
#ifndef CMISSIONENDLABELS_HPP
#define CMISSIONENDLABELS_HPP

#include "../Event/Action.hpp"


struct CMissionEndLabel : CActBase {
	CModel *  noiseBottom;     // 0x44, FileGet(eFILETYPE_SPRNORM, 0, 1, 4), drawn always
	CModel *  restartIcon;     // 0x48, FileGet(eFILETYPE_SPRNORM, 0, 1, 7), lit on the entry 1
	CModel *  returnIcon;      // 0x4C, FileGet(eFILETYPE_SPRNORM, 0, 1, 5), lit on the entry 0
	D3DVECTOR         position;      // 0x50, g_spriteOrigins[1][0]
	UINT              missionKind;   // 0x5C, of the pause options (9 to 12 have the third text on the entry 0)
	DWORD             unused_0x60;        // 0
	DWORD             unused_0x64;        // 0
	UINT              shownCursor;   // 0x68, cursor of the parent when the timer started
	float             timer;         // 0x6C, in seconds, up to half a second

	CMissionEndLabel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);   // 0x0010F500
	virtual ~CMissionEndLabel();                                       // 0x0010F610, scalar deleting destructor 0x0010F850
	virtual void Exec0Default();                                   // 0x0010F620
	virtual void DrawListDefault(unsigned phase);                // 0x0010F670

	// Inline slots (the Exec0 passes call Exec0Default; the draw passes of the events and the covered pause call DrawListDefault)
	void Exec0Event();
	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListEvent(unsigned phase)        { DrawListDefault(phase); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
