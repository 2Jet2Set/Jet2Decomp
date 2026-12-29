/* JSRF Decompilation: JSRF/Menu/CSaveMediaMenu.hpp
CSaveMediaMenu, the first page of the save menu (CSaveMenu::children[0]): the nine places a game can be saved
to.
*/
#ifndef CSAVEMEDIAMENU_HPP
#define CSAVEMEDIAMENU_HPP

#include "../Event/Action.hpp"


struct CSaveMediaMenu : CActBase {
	UINT             mode;         // 0x44, constructor argument
	DWORD            unused_0x48;
	int              selected;     // 0x4C, item under the cursor
	int              previous;     // 0x50, the item of the last frame
	CModel *       modeTitle;       // FileGet(eFILETYPE_SPRNORM, 0, 1, mode + 0x91)
	CModel *       hardDisk;        // FileGet(eFILETYPE_SPRNORM, 0, 1, 0x94), item 0
	CModel *       memoryUnit;       // FileGet(eFILETYPE_SPRNORM, 0, 1, 0x95), items 1-8
	CModel *       decorations;       // FileGet(eFILETYPE_SPRNORM, 0, 1, 0x93), the four decorations
	BYTE             pad_0x64[0x88 - 0x64];
	D3DVECTOR        position;     // 0x88
	CModel * background;       // FileGet(eFILETYPE_SPRNORM, 0, 1, 0x90)
	Motion * backgroundAnim;     // FileGet(eFILETYPE_SPRNORM, 0, 2, 0x15)
	float            frame;        // 0x9C, of backgroundAnim
	float            blend;        // 0xA0, 0 to 1 and back
	float            step;         // 0xA4, direction of blend
	float            pulse;        // 0xA8, counts down from 0.5 and grows the selected item
	UINT             state;        // 0xAC, 0 and 1 start, 3 runs
	DWORD            unused_0xB0;
	BYTE             pad_0xB4[0xD8 - 0xB4];

	CSaveMediaMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode);
	virtual ~CSaveMediaMenu();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// Execute and draw as in the Default state
	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
