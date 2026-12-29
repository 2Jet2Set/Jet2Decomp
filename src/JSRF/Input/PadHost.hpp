/* JSRF Decompilation: JSRF/Input/PadHost.hpp
The state of the pads, g_inputs, and the masks of their buttons.
*/

#ifndef PADHOST_HPP
#define PADHOST_HPP

#include <stddef.h>
#include <xtl.h>
#include "../CMusashi.hpp"

#include "PadState.hpp"
#include "../Core/GameHelpers.hpp"
#include "../../MUSASHI/MMath.hpp"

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

// The state of a pad
struct Inputs {
	UINT  downButtonMask;      // 0x00, all that are down
	UINT  heldButtonMask;      // 0x04
	UINT  pressedButtonMask;   // 0x08
	UINT  releasedButtonMask;  // 0x0C
	int   armedButtonMask;     // those that have been up since DisarmButtons, the only ones in the last three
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
// A copy of the state of the active controller; as it lies right behind g_inputs, g_inputs[4] is the same
extern Inputs g_activeControllerInput;

void __cdecl InitInputs(void);
void __stdcall readInput(void);
void __cdecl DisarmButtons(void);

extern UINT g_activeController;
extern int g_inputManagerRecreated;   // 0 while ReadControllers reads the controllers anew, 1 when it had to make the manager again

#endif
