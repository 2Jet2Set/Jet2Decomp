/* JSRF Decompilation: JSRF/Menu/CCharacterPortraits.hpp
CCharacterPortraits, the page of the pause screen with the portraits of the characters.
*/
#ifndef CCHARACTERPORTRAITS_HPP
#define CCHARACTERPORTRAITS_HPP

#include "../Event/Action.hpp"


// vtable 0x001D2BB0
struct CCharacterPortraits : CActBase {
	enum {
		STATE_NEW,
		STATE_START,   // a defect: nothing sets it, so the highlight stands still
		STATE_RUNS = 3
	};

	int              cur;          // 0x44, the item under the cursor
	int              prev;         // 0x48
	CModel * frames[2];      // 0x4C
	CModel * portraits[24];   // 0x54
	D3DVECTOR        position;     // 0xB4
	DWORD            unused_0xC0[2];
	int              state;        // 0xC8
	DWORD            unused_0xCC;
	CModel * corners;        // 0xD0
	Motion * cornersAnim;  // 0xD4
	float            cornersFrame; // 0xD8
	CModel * background;
	float            blend;        // 0xE0
	float            blendStep;    // 0xE4

	CCharacterPortraits(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CCharacterPortraits();
	virtual void Exec0Default();
	virtual void Exec0CoveredPause();
	virtual void DrawListCoveredPause(unsigned pass);
	void Exec0Event() { Exec0Default(); }
	void Exec0FreezeCam() { Exec0Default(); }
};

#endif
