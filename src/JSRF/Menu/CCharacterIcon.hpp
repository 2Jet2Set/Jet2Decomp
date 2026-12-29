/* JSRF Decompilation: JSRF/Menu/CCharacterIcon.hpp
CCharacterIcon, a character icon and a looping sprite, which a message window (CMessageWindow) of type 0 makes
and which live until the window lets them go.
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
