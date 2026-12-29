/* JSRF Decompilation: JSRF/Mission/Countdown.hpp
CCountdown (vtable 0x001D23B0), the "3, 2, 1, go" of a mission: four sprites that come one after the other and
shrink while they fade in. It runs only in the default state and the uncovered pause.
*/

#ifndef COUNTDOWN_HPP
#define COUNTDOWN_HPP

#include "../Hud/CStaminaGauge.hpp"   // the HUD cells and the sprite types
#include "CMissionWindow.hpp"   // CMissionWindow (the creator of the mission manager parts)
#include "../Sound/CTrtADXStreamManagerXbox.hpp"

struct CCountdown : CActBase {
	enum {
		MODE_321GO, // the countdown of the mission
		MODE_GO,    // "GO!" alone
		MODE_OK     // "OK!"
	};

	enum {
		FLAG_TELLS_WINDOW = 1 << 31 // when it ends
	};

	enum {
		STATE_NEW,
		STATE_WAITS_FOR_VOICE,
		STATE_SHOWS,
		STATE_PAUSES,
		STATE_FADES_OUT,
		STATE_ENDS
	};

	int                flags;          // 0x44
	DWORD              unused_0x48;
	D3DVECTOR          position;       // 0x4C
	UINT               mode;           // 0x58, MODE_
	CModel *   sprites[4];       // 0x5C, 3, 2, 1, go, or the word alone
	Motion *   animations[4];  // 0x6C
	DWORD              unused_0x7C[4];
	float              alpha[4];       // 0x8C, how visible each sprite is
	float              size[4];        // 0x9C, from 1 down; the scale is 1.5 + 3 * size while the sprite fades in
	int                index;          // 0xAC, the sprite that is shown
	int                state;          // 0xB0
	UINT               counter;        // 0xB4

	CCountdown(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, int mode, UINT flags);
	virtual ~CCountdown();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0UncoveredPause();
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
