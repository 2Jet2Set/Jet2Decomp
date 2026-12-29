/* JSRF Decompilation: JSRF/Hud/CScrollingText.hpp
CScrollingText, a line of text that scrolls through the pause screen, like CMarquee.
*/
#ifndef CSCROLLINGTEXT_HPP
#define CSCROLLINGTEXT_HPP

#include "../Event/Action.hpp"

// Scrolling line of text (vtable 0x1D3770), like CMarquee
struct CScrollingText : CActBase {
	char * text;     // 0x44
	float  unusedX;   // constructor argument
	float  y;        // 0x4C
	void * unused_0x50;
	float  x;        // 0x54, starts at 640.0
	float  y2;       // 0x58
	BYTE   pad_0x5C[4];
	float  speed;    // 0x60
	float  width;    // 0x64
	BYTE   pad_0x68[4];
	int    state;    // 0x6C
	int    unused_0x70;

	CScrollingText(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, float unusedX, float y, float speed, char * text);
	virtual ~CScrollingText();
	virtual void Exec0Default();
	virtual void Exec0CoveredPause();
	virtual void DrawListCoveredPause(unsigned pass);
	void Exec0Event() { Exec0Default(); }
	void Exec0FreezeCam() { Exec0Default(); }
};

#endif
