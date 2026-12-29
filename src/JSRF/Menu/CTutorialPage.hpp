/* JSRF Decompilation: JSRF/Menu/CTutorialPage.hpp
CTutorialPage, the page of the full garage menu with one of 13 tutorial entries: two sprites, a name and a
description.
*/
#ifndef CTUTORIALPAGE_HPP
#define CTUTORIALPAGE_HPP

#include "../Event/Action.hpp"


struct CTutorialPage : CActBase {
	enum {
		STATE_NEW,
		STATE_START,
		STATE_RUNS = 3
	};

	DWORD            unused_0x44;
	int              selected;      // the item under the cursor
	int              previous;      // the one that is shown
	CModel * pageTitle;       // 0x50
	CModel * sprites[2];      // 0x54, an entry shows one of the two
	BYTE             pad_0x5C[0x80 - 0x5C];
	D3DVECTOR        position;      // 0x80
	CModel * background;      // 0x8C
	Motion * anim;          // 0x90, of the background
	float            animFrame;     // 0x94
	CModel * overlay;         // 0x98
	float            amount;        // 0x9C, how far the picture is lit
	float            step;          // 0xA0
	float            flash;         // 0xA4
	UINT             state;         // 0xA8
	DWORD            unused_0xAC;

	CTutorialPage(CActBase * parent, eACTID index, UINT bitfieldValue);
	virtual ~CTutorialPage();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	void DrawSpriteHighlight(int index, float amount);

	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
