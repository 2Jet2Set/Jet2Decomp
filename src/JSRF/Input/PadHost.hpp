/* JSRF Decompilation: JSRF/Input/PadHost.hpp
Types of the object 0x00065940-0x00065CAF: the pad state that the game loop
reads from CMusashi once per frame (g_inputs).
*/

#ifndef PADHOST_HPP
#define PADHOST_HPP

#include <stddef.h>
#include <xtl.h>
#include "../CMusashi.hpp"

// The state of one pad as CMusashi keeps it
#include "PadState.hpp"


// The buttons of a pad in the masks of Inputs (readInput)
enum ePAD {
	ePAD_START     = 1 <<  0,
	ePAD_BACK      = 1 <<  1,
	ePAD_A         = 1 <<  2,
	ePAD_B         = 1 <<  3,
	ePAD_BLACK     = 1 <<  4,
	ePAD_X         = 1 <<  5,
	ePAD_Y         = 1 <<  6,
	ePAD_WHITE     = 1 <<  7,
	ePAD_LTRIGGER  = 1 <<  8,
	ePAD_RTRIGGER  = 1 <<  9,
	ePAD_LTHUMB    = 1 << 10,
	ePAD_RTHUMB    = 1 << 11,
	ePAD_UP        = 1 << 12,
	ePAD_DOWN      = 1 << 13,
	ePAD_LEFT      = 1 << 14,
	ePAD_RIGHT     = 1 << 15,
	ePAD_ANYBUTTON = 0xFFF // all but the directions
};

// What the versus menus make of them: a byte per pad
enum eMENUBUTTON {
	eMENUBUTTON_CONFIRM = 0x05, // A or START
	eMENUBUTTON_CANCEL  = 0x0A, // B or BACK
	eMENUBUTTON_UP      = 0x10,
	eMENUBUTTON_DOWN    = 0x20,
	eMENUBUTTON_LEFT    = 0x40,
	eMENUBUTTON_RIGHT   = 0x80
};

// Pad state, one per controller at 0x00251DE0 (stride 0x40)
struct Inputs {
	UINT  downButtonMask;      // 0x00
	UINT  heldButtonMask;      // 0x04
	UINT  pressedButtonMask;   // 0x08
	UINT  releasedButtonMask;  // 0x0C
	int   armedButtonMask;
	float lStickX;
	float lStickY;
	float rStickX1;
	float rStickX2;
	float rStickY1;
	float rStickY2;
	float rTrigger;
	float lTrigger;
	int   lStickAngle;
	float lStickMagnitude;
	BOOL  connected;
};

extern Inputs g_inputs[4];
// The pad state of the active controller (0x00251EE0), right after g_inputs
extern Inputs g_activeControllerInput;

extern CMusashi * g_lpMusashi;

void __cdecl InitInputs(void);
void __stdcall readInput(void);
void __cdecl DisarmButtons(void);

float __cdecl FSqrt(float x);
int xyToAngle(float x, float y);
extern UINT g_activeController;
extern int g_inputManagerRecreated;

#endif
