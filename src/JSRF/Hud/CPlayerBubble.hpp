/* JSRF Decompilation: JSRF/Hud/CPlayerBubble.hpp
CPlayerBubble, a speech bubble on the screen at a point of the player. It shows the size of the tag, a talking
face, or the START button, during which ePAUSEMENU_CITYFULL is set.
*/

#ifndef CPLAYERBUBBLE_HPP
#define CPLAYERBUBBLE_HPP

#include "../Menu/CClearScreen.hpp"   // CMissionWindow, and CharacterGridMenu.hpp (CModel, Motion)
#include "../Menu/CPauseScreen.hpp"   // SetPauseMenuFlag

struct CPlayerBubble : CActBase {
	enum {
		KIND_TAG_SIZE,
		KIND_TALK,
		KIND_START_BUTTON
	};

	enum {
		STATE_NEW,
		STATE_HIDDEN,
		STATE_OPENS,
		STATE_OPEN,
		STATE_CLOSES = 5
	};

	int               state;        // 0x44
	int               player;       // 0x48, the owner's viewport
	CModel *  sprite;         // 0x4C
	Motion *  animation;    // 0x50, the one that runs
	float             frame;        // 0x54
	Motion *  openAnimation; // 0x58, of the START button
	Motion *  loopAnimation; // 0x5C, of the START button
	int               kind;         // 0x60, KIND_
	int               unused_0x64;    // -1 at first
	int               unused_0x68;
	float             screen[2];    // 0x6C
	D3DVECTOR         offset;       // 0x74, (-32, 24, 1220)
	DWORD             unused_0x80;
	DWORD             unused_0x84;
	DWORD             unused_0x88;
	int               shown;        // 0x8C
	eACTID            ownerId;      // 0x90

	CPlayerBubble(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int kind);
	virtual ~CPlayerBubble();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void PlaceSprite(D3DVECTOR * out);
	void StepTagSize();
	void StepTalk();
	void StepStartButton();
};

typedef void (CPlayerBubble::*PlayerBubbleState)();

#endif
