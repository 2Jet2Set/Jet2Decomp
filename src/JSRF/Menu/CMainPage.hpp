/* JSRF Decompilation: JSRF/Menu/CMainPage.hpp
CMainPage, the first page of the full garage menu: a row of six sprites and a background.
*/
#ifndef CMAINPAGE_HPP
#define CMAINPAGE_HPP

#include "../Event/Action.hpp"


struct CMainPage : CActBase {
	enum {
		STATE_NEW,
		STATE_START,
		STATE_RUNS = 3
	};

	DWORD            unused_0x44;
	int              selected;      // the item under the cursor
	int              previous;      // the one that is shown
	CModel * sprites[6];      // 0x50
	BYTE             pad_0x68[0x80 - 0x68];
	D3DVECTOR        position;      // 0x80
	CModel * background;      // 0x8C
	Motion * anim;         // 0x90
	float            animFrame;     // 0x94
	float            amount;        // 0x98, how far the highlighted sprite is lit
	float            step;          // 0x9C
	float            flash;         // 0xA0
	UINT             state;         // 0xA4
	DWORD            unused_0xA8;

	CMainPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CMainPage();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	void DrawSpriteLit(int index, float amount);
	void DrawSpriteDim(int index);

	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
