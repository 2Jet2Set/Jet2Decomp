/* JSRF Decompilation: JSRF/Menu/CSaveConfirmMenu.hpp
CSaveConfirmMenu, the last page of the save menu (CSaveMenu::children[2]): two buttons and a message.
*/
#ifndef CSAVECONFIRMMENU_HPP
#define CSAVECONFIRMMENU_HPP

#include "../Event/Action.hpp"

struct CSaveConfirmMenu : CActBase {
	DWORD      unused_0x44;
	int        selected;     // 0x48, button under the cursor
	int        previous;     // 0x4C, the button of the last frame
	CModel * buttons[2];     // 0x50, FileGet(eFILETYPE_SPRNORM, 0, 1, 0x9A and 0x9B)
	BYTE       pad_0x58[0x60 - 0x58];
	D3DVECTOR  position;     // 0x60
	UINT       state;        // 0x6C, 0 and 1 start, 3 runs
	DWORD      unused_0x70;         // 0x70, set to 0 by the constructor only
	float      blend;        // 0x74, 0 to 1 and back
	float      step;         // 0x78, direction of blend
	float      pulse;        // 0x7C, counts down from 0.5 and grows the selected button
	int        message;      // 0x80, index in saveScreenMessages, or -1 for none

	CSaveConfirmMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CSaveConfirmMenu();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void SetMessage(int messageIndex);

	// Execute and draw as in the Default state
	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
