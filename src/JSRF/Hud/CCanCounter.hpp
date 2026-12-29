/* JSRF Decompilation: JSRF/Hud/CCanCounter.hpp
CCanCounter, the counter of the spray cans in a player's window (CMissionWindow): two digits and a can that
plays its animation when the number changes.
*/

#ifndef CCANCOUNTER_HPP
#define CCANCOUNTER_HPP

#include "CStaminaGauge.hpp"   // the quad object, the tables of glyphs, g_alphaBlendEnabled
#include "../Mission/CMissionWindow.hpp"   // CMissionWindow (the owner)

void __cdecl MakeWindowThrowOrFall(UINT ActID, int type, int modelKind, float throwAngle);

// Where the counter and its can sit, by player + 4 * the number of cameras
extern float g_canCounterX;
extern float g_canCounterY;
extern float g_canCounterPlaces[][3];
extern float g_canSpriteOffsets[][3];

struct CCanCounter : CActBase {
	enum {
		STATE_NEW,
		STATE_WAITS,
		STATE_PLAYS_ANIMATION
	};

	CModel *   sprite;        // 0x44, the can
	Motion *   animation;   // 0x48
	float              frame;       // 0x4C
	CQuadBatch *      quad;        // 0x50, the digits
	UINT               saved;       // 0x54, the number of quads in the batch
	MenuVertex     vertices[4]; // 0x58, one digit
	int                value;       // 0xB8, the cans
	int                shown;       // 0xBC, the value of the last frame
	int                startCans;
	UINT               up;          // 0xC4, how many came with the last change
	UINT               down;        // 0xC8, how many went, in fives
	int                pending;     // 0xCC, still to be added one by one
	int                digits[2];   // 0xD0, of value, 0 in front
	int                limit;       // 0xD8
	int                player;      // 0xDC, the owner's viewport
	float              scale;       // 0xE0, 1.0, 1.4 with more than one camera
	int                texIndex;    // 0xE4
	DWORD              unused_0xE8;
	int                state;       // 0xEC
	UINT               counter;     // 0xF0
	float              position[3]; // 0xF4
	eACTID             ownerId;     // 0x100

	CCanCounter(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CCanCounter();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void PlayCanAnimation();
	void AddCans(int count);
	void SetCanCount(UINT cans);
};

#endif
