/* JSRF Decompilation: JSRF/Hud/CScrollingText.hpp
CScrollingText, a line of text that scrolls through the pause screen, like CMarquee.
*/
#ifndef CSCROLLINGTEXT_HPP
#define CSCROLLINGTEXT_HPP

#include "../Event/Action.hpp"

// vtable 0x001D3770
struct CScrollingText : CActBase {
	enum {
		STATE_NEW,
		STATE_SCROLLS
	};

	char * text;     // 0x44
	float  unusedX;
	float  y;        // 0x4C
	void * unused_0x50;
	float  x;        // 0x54, starts at 640
	float  y2;       // 0x58
	DWORD  unused_0x5C;
	float  speed;    // 0x60
	float  width;    // 0x64
	DWORD  unused_0x68;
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
