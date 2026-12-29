/* JSRF Decompilation: JSRF/Menu/CSaveMediaMenu.hpp
CSaveMediaMenu, the first page of the save menu (CSaveMenu::children[0]): the nine places a game can be saved
to.
*/
#ifndef CSAVEMEDIAMENU_HPP
#define CSAVEMEDIAMENU_HPP

#include "../Event/Action.hpp"


struct CSaveMediaMenu : CActBase {
	enum {
		STATE_NEW,
		STATE_START,
		STATE_RUNS = 3
	};

	UINT             mode;         // 0x44, eSAVEMODE
	DWORD            unused_0x48;
	int              selected;     // 0x4C, the item under the cursor
	int              previous;     // 0x50, the item of the last frame
	CModel *       modeTitle;
	CModel *       hardDisk;        // of the item 0
	CModel *       memoryUnit;       // of the items 1 to 8
	CModel *       decorations;       // the four decorations
	BYTE             pad_0x64[0x88 - 0x64];
	D3DVECTOR        position;     // 0x88
	CModel * background;
	Motion * backgroundAnim;
	float            frame;        // 0x9C, of backgroundAnim
	float            blend;        // 0xA0, 0 to 1 and back
	float            step;         // 0xA4, of blend
	float            pulse;        // 0xA8, counts down from 0.5 and grows the selected item
	UINT             state;        // 0xAC
	DWORD            unused_0xB0;
	BYTE             pad_0xB4[0xD8 - 0xB4];

	CSaveMediaMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode);
	virtual ~CSaveMediaMenu();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
