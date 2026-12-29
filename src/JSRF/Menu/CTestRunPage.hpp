/* JSRF Decompilation: JSRF/Menu/CTestRunPage.hpp
CTestRunPage, a page of the full garage menu: a background, the title and a row of four sprites.
*/
#ifndef CTESTRUNPAGE_HPP
#define CTESTRUNPAGE_HPP

#include "../Event/Action.hpp"


struct CTestRunPage : CActBase {
	enum {
		STATE_NEW,
		STATE_START,
		STATE_RUNS = 3
	};

	DWORD            unused_0x44;
	int              selected;      // the item under the cursor
	int              previous;      // the one that is shown
	CModel * pageTitle;       // 0x50
	CModel * sprites[4];      // 0x54
	BYTE             pad_0x64[0x74 - 0x64];
	D3DVECTOR        position;      // 0x74
	CModel * background;      // 0x80
	Motion * anim;          // 0x84
	float            animFrame;     // 0x88
	float            amount;        // 0x8C, how far the highlighted sprite is lit
	float            step;          // 0x90
	float            flash;         // 0x94
	UINT             state;         // 0x98
	DWORD            unused_0x9C;

	CTestRunPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CTestRunPage();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	void DrawSpriteLit(int index, float amount);
	void DrawSpriteDim(int index);

	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
