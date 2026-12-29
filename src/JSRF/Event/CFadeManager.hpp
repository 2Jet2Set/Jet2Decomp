/* JSRF Decompilation: JSRF/Event/CFadeManager.hpp
The screen fade of the game (vtable 0x001C4D10).
*/
#ifndef CFADEMANAGER_HPP
#define CFADEMANAGER_HPP

#include "Action.hpp"
#include "../../MUSASHI/MMatrix.hpp"

struct CFadeManager : CDrawBase {
	float      m_fColour[4];       // 0x98, (a, r, g, b)
	float      m_fEndColour[4];    // 0xA8
	float      m_fSpeed;           // 0xB8
	DWORD      m_dwCurrentColour;  // 0xBC
	BOOL       m_bFadeOver;        // 0xC0

	virtual ~CFadeManager();
	void SetStartColour(DWORD packed);
	void SetEndColour(DWORD packed, float fSpeed);
	DWORD PackColour(float * colour);

	void Exec0Default();
	void DrawListDefault(unsigned);

	// the fade goes on in every state of the game,
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	// but is not drawn in the freeze camera and the uncovered pause
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }

	CFadeManager(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
};

void SetFadeStartColour(DWORD packed);
void SetFadeEndColour(DWORD packed, float fSpeed);
BOOL IsFadeOver();

#endif
