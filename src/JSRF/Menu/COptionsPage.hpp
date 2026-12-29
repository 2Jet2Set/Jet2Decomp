/* JSRF Decompilation: JSRF/Menu/COptionsPage.hpp
COptionsPage, the page of the full garage menu with the options: three sprites, two icons and two sliders.
*/
#ifndef COPTIONSPAGE_HPP
#define COPTIONSPAGE_HPP

#include "../Event/Action.hpp"


struct COptionsPage : CActBase {
	enum {
		STATE_NEW,
		STATE_START,
		STATE_RUNS = 3
	};

	DWORD            unused_0x44;
	int              selected;      // the item under the cursor
	int              previous;      // the one that is shown
	union {                  // 0x50, ItemValue(13, i); the first is the highlighted icon, the others are
		int   value;         // the frames of the sliders, read as floats by DrawListDefault
		float fValue;
	}                values[3];
	int              shown[3];      // 0x5C, as last drawn; a change plays a sound
	CModel * pageTitle;       // 0x68
	CModel * sprites[3];      // 0x6C
	BYTE             pad_0x78[0x84 - 0x78];
	D3DVECTOR        position;      // 0x84
	CModel * icons[2];        // 0x90
	CModel * sliders[2];      // 0x98
	Motion * sliderAnim;    // 0xA0
	DWORD            unused_0xA4;
	DWORD            unused_0xA8;
	CModel * background;      // 0xAC
	Motion * anim;          // 0xB0
	float            animFrame;     // 0xB4
	DWORD            amount;
	float            step;          // 0xBC
	float            flash;         // 0xC0
	UINT             state;         // 0xC4
	DWORD            unused_0xC8;

	COptionsPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~COptionsPage();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	void DrawSpriteTinted(CModel * sprite, float amount);

	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
