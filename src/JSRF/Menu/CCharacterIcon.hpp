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
	enum {
		STATE_NEW,
		STATE_START,
		STATE_SHOWN,
		STATE_LEAVES = 4,
		STATE_ENDS
	};

	int                   character;   // 0x44, of the icon
	CModel *    sprite;        // 0x48
	CModel *    icon;          // 0x4C
	D3DVECTOR             position;    // 0x50
	Motion * animation;   // 0x5C
	DWORD                 unused_0x60;
	float                 frame;       // 0x64
	UINT                  state;       // 0x68
	UINT                  unused_0x6C;

	CCharacterIcon(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int character);
	virtual ~CCharacterIcon();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
