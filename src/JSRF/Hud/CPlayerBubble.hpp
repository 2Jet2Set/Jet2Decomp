/* JSRF Decompilation: JSRF/Hud/CPlayerBubble.hpp
Declarations for the object at 0x001005F0 (see CPlayerBubble.cpp): the action
CPlayerBubble (vtable 0x001D1D00, 16 slots), a speech bubble drawn on the screen at a point of the player. It has three versions with a state function each: kind 0 shows the size of the tag, 1 a talking face, 2 the START button.
*/

#ifndef CPLAYERBUBBLE_HPP
#define CPLAYERBUBBLE_HPP

#include "../Menu/CClearScreen.hpp"   // CMissionWindow, and CharacterGridMenu.hpp (CModel, Motion)

void SetPauseMenuFlag(int kind, BOOL set);

struct CPlayerBubble : CActBase {
	int               state;        // 0x44, of the state function
	int               player;       // 0x48, the owner's viewport (CMissionWindow::GetViewportIndex)
	CModel *  sprite;         // 0x4C, FileGet(eFILETYPE_SPRNORM, 0, 1, n)
	Motion *  animation;    // 0x50, the one that runs
	float             frame;        // 0x54
	Motion *  openAnimation; // 0x58, kind 2: FileGet(eFILETYPE_SPRNORM, 0, 2, 0x2D)
	Motion *  loopAnimation; // 0x5C, kind 2: FileGet(eFILETYPE_SPRNORM, 0, 2, 0x2E)
	int               kind;         // 0x60, constructor argument 5 (0, 1 or 2): the state function and the files
	int               unused_0x64;    // -1 at first
	int               unused_0x68;
	float             screen[2];    // 0x6C, the point of the player on the screen (CMGameGL slot 0x90)
	D3DVECTOR         offset;       // 0x74, (-32, 24, 1220)
	DWORD             unused_0x80;
	DWORD             unused_0x84;
	DWORD             unused_0x88;
	int               shown;        // 0x8C, 1 when the sprite is drawn
	eACTID            ownerId;      // 0x90, constructor argument 4

	CPlayerBubble(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int kind);   // 0x001005F0
	virtual ~CPlayerBubble();                                       // 0x00100710, scalar deleting destructor 0x00100D60
	virtual void Exec0Default();                                   // 0x00100770
	virtual void DrawListDefault(unsigned phase);                // 0x00100D80

	// Inline slots (the Exec0 passes of the other states call Exec0Default; the draw slots are the base body)
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	void PlaceSprite(float * out);
	void StepTagSize();
	void StepTalk();
	void StepStartButton();
};

typedef void (CPlayerBubble::*PlayerBubbleState)();

#endif
