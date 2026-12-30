/* JSRF Decompilation: JSRF/Hud/CTotalCounter.hpp
CTotalCounter, the total on the clear screen (CClearScreen): seven digits that turn until they stop on their
number.
*/
#ifndef CTOTALCOUNTER_HPP
#define CTOTALCOUNTER_HPP
#include "../Menu/CharacterGridMenu.hpp"
struct CTotalCounter : CActBase {
	enum {
		STATE_NEW,
		STATE_WAITS,
		STATE_TURNS,
		STATE_DONE,
		STATE_ALL_AT_ONCE
	};

	CQuadBatch * quad;       // 0x44
	UINT saved;              // 0x48
	int digits[7];           // 0x4C, where they stop
	int shown[7];            // 0x68
	int next[7];             // 0x84, -1 where the digit stays
	DWORD unused_0xA0[7];
	int current;             // 0xBC, the digit that all turning places show
	MenuVertex vertices[4]; // 0xC0
	DWORD unused_0x120;
	int texIndex;            // 0x124
	UINT state;              // 0x128
	UINT counter;            // 0x12C
	float slide;             // 0x130
	DWORD * done;            // as in CCaption; is cleared at the start, and nothing sets it
	UINT kind;
	UINT column;
	float xOffset;           // 0x140, 140 in the column 1
	UINT value;              // 0x144
	int digit;               // 0x148, the one that stops next
	int cycles;              // 0x14C
	int digitCount;          // 0x150
	DWORD unused_0x154[4];
	CTotalCounter(CActBase *,eACTID,eACTFLAG,UINT,UINT,UINT,DWORD *);
	virtual ~CTotalCounter();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	void Exec0Event() { Exec0Default(); }
	void DrawListEvent(unsigned arg) { DrawListDefault(arg); }
};

extern D3DRECT g_totalViewports[4];
extern float g_totalDigitX[7];
extern float g_totalDigitY[11];

#endif
