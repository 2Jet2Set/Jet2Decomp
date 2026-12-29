/* JSRF Decompilation: JSRF/Menu/COptionsPage.hpp
COptionsPage, the page of the full garage menu with the options: three sprites, two icons and two sliders.
*/
#ifndef COPTIONSPAGE_HPP
#define COPTIONSPAGE_HPP

#include "../Event/Action.hpp"


struct COptionsPage : CActBase {
	DWORD            unused_0x44;
	int              selected;      // the menu's page 13 selection, PageSelection(13)
	int              previous;      // same, the one that is shown
	union {                  // 0x50, ItemValue(13, i); the first is the highlighted icon, the others are
		int   value;         //       the frames of the sliders, read as floats by DrawListDefault
		float fValue;
	}                values[3];
	int              shown[3];      // 0x5C, the values that were last shown (a change plays a sound)
	CModel * pageTitle;       // 0x68, FileGet(eFILETYPE_GARAGE, 0, 2, 0x37)
	CModel * sprites[3];      // 0x6C, FileGet(eFILETYPE_GARAGE, 0, 2, 0x3A - i)
	BYTE             pad_0x78[0x84 - 0x78];
	D3DVECTOR        position;      // 0x84
	CModel * icons[2];        // 0x90, FileGet(eFILETYPE_GARAGE, 0, 2, 0x3B / 0x3C)
	CModel * sliders[2];      // 0x98, FileGet(eFILETYPE_GARAGE, 0, 2, 0x3D / 0x3E)
	Motion * sliderAnim;    // 0xA0, FileGet(eFILETYPE_GARAGE, 0, 3, 1)
	DWORD            unused_0xA4;
	DWORD            unused_0xA8;
	CModel * background;      // 0xAC, FileGet(eFILETYPE_GARAGE, 0, 2, 0x36)
	Motion * anim;          // 0xB0, FileGet(eFILETYPE_GARAGE, 0, 3, 0)
	float            animFrame;     // 0xB4
	DWORD            amount;
	float            step;          // 0xBC, 1.0
	float            flash;         // 0xC0, 0.5
	UINT             state;         // 0xC4
	DWORD            unused_0xC8;

	COptionsPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~COptionsPage();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	void DrawSpriteTinted(CModel * sprite, float amount);

	// Not overridden: execute and draw as in the Default state
	void Exec0CoveredPause()   { Exec0Default(); }
	void DrawListCoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
