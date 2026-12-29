/* JSRF Decompilation: JSRF/Menu/CSaveSlots.hpp
CSaveSlots, the page of the save menu with the three slots (CSaveMenu::children[1]).
*/
#ifndef CSAVESLOTS_HPP
#define CSAVESLOTS_HPP

#include "../Event/Action.hpp"


struct CSaveSlots : CActBase {
	enum {
		STATE_NEW,
		STATE_START,
		STATE_RUNS = 3
	};

	DWORD            unused_0x44;
	int              selected;     // 0x48, the slot under the cursor
	int              previous;     // 0x4C, the slot of the last frame
	DWORD            source;
	UINT             mode;         // 0x54, eSAVEMODE
	CModel * modeTitle;
	CModel *       slots[3];       // 0x5C, by slot
	CModel * headerSprite;
	Motion * headerAnim;
	float            headerFrame;     // of headerAnim
	DWORD            unused_0x74;
	DWORD            unused_0x78;
	DWORD            unused_0x7C;
	CModel * background;
	Motion * backgroundAnim;
	float            backgroundFrame;     // of backgroundAnim
	D3DVECTOR        position;     // 0x8C
	UINT             state;        // 0x98
	DWORD            unused_0x9C;

	CSaveSlots(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode, int source);
	virtual ~CSaveSlots();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
