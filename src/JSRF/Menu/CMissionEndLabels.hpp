/* JSRF Decompilation: JSRF/Menu/CMissionEndLabels.hpp
CMissionEndLabel, the two choices at the end of a mission with the text of the one under the cursor of its
parent.
*/
#ifndef CMISSIONENDLABELS_HPP
#define CMISSIONENDLABELS_HPP

#include "../Event/Action.hpp"


struct CMissionEndLabel : CActBase {
	CModel *  noiseBottom;     // 0x44, drawn always
	CModel *  restartIcon;     // 0x48, lit on ENTRY_RESTART
	CModel *  returnIcon;      // 0x4C, lit on ENTRY_RETURN
	D3DVECTOR         position;      // 0x50
	UINT              missionKind;   // 0x5C, eMISSIONTYPE; the test runs have another text for ENTRY_RETURN
	DWORD             unused_0x60;
	DWORD             unused_0x64;
	UINT              shownCursor;   // 0x68, the parent's cursor when the timer started
	float             timer;         // 0x6C, in seconds, up to half a second

	CMissionEndLabel(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CMissionEndLabel();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event();
	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListEvent(unsigned phase)        { DrawListDefault(phase); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
