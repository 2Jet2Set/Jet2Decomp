/* JSRF Decompilation: JSRF/Mission/Countdown.hpp
CCountdown (vtable 0x001D23B0), the "3, 2, 1, go" of a mission: four sprites that come one after the other and
shrink while they fade in. It runs only in the default state and the uncovered pause.
*/

#ifndef COUNTDOWN_HPP
#define COUNTDOWN_HPP

#include "../Hud/CStaminaGauge.hpp"   // the HUD cells and the sprite types
#include "CMissionWindow.hpp"   // CMissionWindow (the creator of the mission manager parts)

UINT GetVoiceLine1State();
void playVoiceLine(UINT voiceLineId);

struct CCountdown : CActBase {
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
	DWORD              unused_0x48;          // 0
	D3DVECTOR          position;       // 0x4C, g_spriteOrigins[1][0]
	UINT               mode;           // 0x58, 0 the countdown of the mission, 1 and 2 a single word
	CModel *   sprites[4];       // 0x5C, FileGet(eFILETYPE_SPRNORM, 0, 1, ...): 3, 2, 1, go (mode 0), the one word of mode 1 and 2
	Motion *   animations[4];  // 0x6C, FileGet(eFILETYPE_SPRNORM, 0, 2, ...)
	DWORD              unused_0x7C[4];
	float              alpha[4];       // 0x8C, how visible each sprite is
	float              size[4];        // 0x9C, 1 at first; the sprite is drawn at size * 3 + 1.5 while it fades in
	int                index;          // 0xAC, the sprite that is shown
	int                state;          // 0xB0
	UINT               counter;        // 0xB4

	CCountdown(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, int mode, UINT flags);
	virtual ~CCountdown();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// The countdown goes on in the uncovered pause only
	void Exec0UncoveredPause();
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
