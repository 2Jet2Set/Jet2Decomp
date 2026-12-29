/* JSRF Decompilation: JSRF/Input/PadHost.cpp
The pads as the game reads them: once a frame the four controllers of CMusashi become g_inputs.
*/

#include "PadHost.hpp"

#define BIT(word, n) (((word) >> (n)) & 1)

// Address: 0x00065940
// Status: matching
void __cdecl InitInputs(void) {
	g_inputManagerRecreated = 0;
	for (UINT i = 0; i < 4; i++) {
		g_inputs[i].pressedButtonMask = 0;
		g_inputs[i].releasedButtonMask = 0;
		g_inputs[i].heldButtonMask = 0;
		g_inputs[i].downButtonMask = 0;
		g_inputs[i].armedButtonMask = 0;
		g_inputs[i].lStickX = 0;
		g_inputs[i].lStickY = 0;
		g_inputs[i].rStickX1 = 0;
		g_inputs[i].rStickX2 = 0;
		g_inputs[i].rStickY1 = 0;
		g_inputs[i].rStickY2 = 0;
		g_inputs[i].lTrigger = 0;
		g_inputs[i].rTrigger = 0;
		g_inputs[i].lStickAngle = 0;
		g_inputs[i].lStickMagnitude = 0;
	}
	g_lpMusashi->ReadControllers();
}

// Address: 0x000659C0
// Status: matching
// Turns the controllers of CMusashi into g_inputs. A button that is down at DisarmButtons counts
// only after it has been let go.
void __stdcall readInput(void) {
	g_lpMusashi->ReadControllers();
	UINT i = 0;
	do {
		PadState * pad = &g_lpMusashi->controllers[i];
		int c = pad->buttonsC; // in the order a, b, c it compiles differently
		int b = pad->buttonsB;
		int a = pad->buttonsA;
		UINT down = (((((((((((BIT(c, 31) << 1 | BIT(c, 23)) << 1 | BIT(b, 31)) << 1 | BIT(b, 23)) << 1 | BIT(b, 15)) << 1 |
			BIT(a, 31)) << 1 | BIT(a, 23)) << 1 | BIT(b, 7)) << 1 | BIT(a, 15)) << 1 | BIT(a, 7)) << 1 | BIT(c, 15)) << 1 | BIT(c, 7));
		int hat = pad->hat; // in hundredths of a degree
		if (hat != -1) {
			if (hat <= 0x1194 || hat >= 0x7B0C) {
				down |= ePAD_UP;
			}
			if (hat >= 0x34BC && hat <= 0x57E4) {
				down |= ePAD_DOWN;
			}
			if (hat >= 0x57E4 && hat <= 0x7B0C) {
				down |= ePAD_LEFT;
			}
			if (hat >= 0x1194 && hat <= 0x34BC) {
				down |= ePAD_RIGHT;
			}
		}
		// held is read first and downButtonMask set last: otherwise it compiles differently
		UINT held = g_inputs[i].heldButtonMask;
		UINT start = g_inputs[i].armedButtonMask;
		g_inputs[i].pressedButtonMask = ~held & start & down;
		g_inputs[i].releasedButtonMask = ~down & start & held;
		g_inputs[i].heldButtonMask = start & down;
		g_inputs[i].armedButtonMask = ~down | start;
		g_inputs[i].downButtonMask = down;
		g_inputs[i].lStickX = (float)pad->lStickX * 0.0001f;
		g_inputs[i].lStickY = (float)pad->lStickY * 0.0001f;
		g_inputs[i].rStickX1 = (float)pad->rStickX * 0.0001f;
		g_inputs[i].rStickX2 = (float)pad->rStickX * 0.0001f;
		g_inputs[i].rStickY1 = (float)pad->rStickY * 0.0001f;
		g_inputs[i].rStickY2 = (float)pad->rStickY * 0.0001f;
		g_inputs[i].lTrigger = (float)((pad->buttonsB >> 16) & 0xFF) * (1.0f / 255.0f);
		g_inputs[i].rTrigger = (float)((pad->buttonsB >> 24) & 0xFF) * (1.0f / 255.0f);
		g_inputs[i].lStickAngle = xyToAngle(g_inputs[i].lStickX, -g_inputs[i].lStickY);
		float magnitude = FSqrt(g_inputs[i].lStickX * g_inputs[i].lStickX + g_inputs[i].lStickY * g_inputs[i].lStickY) / FSqrt(2.0f);
		if (magnitude < 0.25f) { // 0 below 0.25, full above 0.7, linear between
			magnitude = 0.0f;
		} else if (magnitude > 0.7f) {
			magnitude = 1.0f;
		} else {
			magnitude = (magnitude - 0.25f) * 2.2222223f;
		}
		g_inputs[i].lStickMagnitude = magnitude;
		g_inputs[i].connected = (g_lpMusashi->connectedMask & (1 << i)) >> i;
		i++;
	} while (i < 4);
	g_activeControllerInput = g_inputs[g_activeController];
}

// Address: 0x00065C80
// Status: matching
void __cdecl DisarmButtons(void) {
	for (UINT i = 0; i < 4; i++) {
		g_inputs[i].armedButtonMask = 0;
	}
}

// Address: 0x00251DD8
int g_inputManagerRecreated = 0;

// Address: 0x00251DE0
Inputs g_inputs[4] = { 0 };

// Address: 0x00251EE0
Inputs g_activeControllerInput = { 0 };

// Address: 0x00251F20
UINT g_activeController = 0;
