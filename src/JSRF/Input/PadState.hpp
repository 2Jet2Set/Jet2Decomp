/* JSRF Decompilation: JSRF/Input/PadState.hpp
A pad as CMusashi keeps it, copied whole from the controller device: the sticks from about -10000 to 10000,
the buttons as three words in which bit 7 of a byte means pressed (the analog buttons count from 0x80 on), and
the hat in hundredths of a degree, -1 when it is centred or there is no pad.
*/

#ifndef PADSTATE_HPP
#define PADSTATE_HPP

struct PadState {
	int   lStickX;       // 0x00
	int   lStickY;       // 0x04
	DWORD unused_0x08[4];
	int   rStickX;       // 0x18
	int   rStickY;       // 0x1C
	int   hat;           // 0x20
	DWORD unused_0x24[3];
	int   buttonsA;      // 0x30
	int   buttonsB;      // 0x34, bytes 2 and 3 the left and right triggers
	int   buttonsC;      // 0x38
	DWORD unused_0x3C[29];
};

#endif
