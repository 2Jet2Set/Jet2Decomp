/* JSRF Decompilation: JSRF/Menu/CMarquee.hpp
CMarquee, a line of text that scrolls from the right edge of the screen to the left.
*/

#ifndef CMARQUEE_HPP
#define CMARQUEE_HPP

#include "../Event/Action.hpp"

// In pixels
float TextStringWidth(float scale, char * text);
void drawText(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);

struct CMarquee : CActBase {
	enum {
		STATE_NEW,
		STATE_SCROLLS
	};

	char * text;     // 0x44
	float  unusedX;
	float  y;        // 0x4C
	void * unused_0x50;
	float  x;        // 0x54, starts at 640
	float  y2;       // 0x58, the same as y
	BYTE   pad_0x5C[4];
	float  speed;    // 0x60, pixels a frame
	float  width;    // 0x64, of the text
	BYTE   pad_0x68[4];
	int    state;    // 0x6C
	int    unused_0x70;

	CMarquee(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, float unusedX, float y, float speed, char * text);
	virtual ~CMarquee();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void DrawListEvent        (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam    (unsigned phase) { DrawListDefault(phase); }
};

#endif
