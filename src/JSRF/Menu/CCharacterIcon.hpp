/* JSRF Decompilation: JSRF/Menu/CCharacterIcon.hpp
Declarations for the object at 0x000FF8E0 (see CCharacterIcon.cpp): the action
CCharacterIcon (vtable 0x001D1C70, 16 slots, 0x70 bytes), a character icon and a
looping sprite that a message window (CMessageWindow, CMessageWindow.hpp) makes
for the type 0 and that lives until the window lets it go.

CMessageWindow.hpp declares this class with only its constructor; it should
include this header instead.
*/

#ifndef CCHARACTERICON_HPP
#define CCHARACTERICON_HPP

#include "../Event/Action.hpp"
#include "../../MUSASHI/MMatrix.hpp"


#include "../Mission/CModel.hpp"
#include "../Player/Motion.hpp"
#include "../Hud/HudLayout.hpp"
extern BOOL g_alphaBlendEnabled;

struct CCharacterIcon : CActBase {
	int                   character;   // 0x44, constructor argument 4: the id of the icon (FileGet CHARICON)
	CModel *    sprite;        // 0x48, FileGet(eFILETYPE_SPRNORM, 0, 1, 2)
	CModel *    icon;          // 0x4C, FileGet(eFILETYPE_CHARICON, character, 0, 0)
	D3DVECTOR             position;    // 0x50, g_spriteOrigins[1][0]
	Motion * animation;   // 0x5C, FileGet(eFILETYPE_SPRNORM, 0, 2, 0x14)
	DWORD                 unused_0x60;
	float                 frame;       // 0x64
	UINT                  state;       // 0x68
	UINT                  unused_0x6C;

	CCharacterIcon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int character);   // 0x000FF8E0
	virtual ~CCharacterIcon();                                       // 0x000FF9B0, scalar deleting destructor 0x000FFB70
	virtual void Exec0Default();                                   // 0x000FF9C0
	virtual void DrawListDefault(unsigned phase);                // 0x000FFA80

	// Inline slots
	void Exec0Event()          { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
