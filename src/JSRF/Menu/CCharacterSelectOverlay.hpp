/* JSRF Decompilation: JSRF/Menu/CCharacterSelectOverlay.hpp
CCharacterSelectOverlay, which the mission manager shows when a character may be picked: a cursor over the 24
cells of the character table, and the previous, the current and the next character with their stat bars.
*/

#ifndef CCHARACTERSELECTOVERLAY_HPP
#define CCHARACTERSELECTOVERLAY_HPP

#include "CCharacterGridTypes.hpp"   // CharacterGridMenu.hpp
#include "CUncoveredPauseMenu.hpp"   // RacePathManager.hpp (RepeatTimer, CModel)
#include "PauseScreen.hpp"   // g_portraitCharIds, g_charPortraitIds
#include "../Hud/CTextBox.hpp"   // drawText, TextStringWidth
#include "../../MUSASHI/MMatrix.hpp"

// One of the 24 cells (0x20 bytes), copied from g_charSelectCells
struct CharSelectCell {
	int   id;           // 0x00, the portrait: index into g_portraitCharIds and the sprites
	DWORD unused_0x04;
	BOOL  unlocked;     // 0x08
	DWORD unused_0x0C;
	DWORD pad_0x10[4];
};

extern CharSelectCell g_charSelectCells[24];
extern char ** statNames[5];

struct CCharacterSelectOverlay : CActBase {
	enum {
		STATE_NEW,
		STATE_WAITS_FOR_FADE,
		STATE_STARTS,
		STATE_READS_INPUT,
		STATE_PAD_MISSING = 5,
		STATE_CANCEL_FADES,
		STATE_ENDS
	};

	UINT                  state;          // 0x44
	DWORD                 unused_0x48;
	D3DVECTOR             position;       // 0x4C, g_spriteOrigins[1][0]
	int                   portrait;       // 0x58, of the character of player 1
	int                   cursor;         // 0x5C, the cell that is picked
	CModel * portraits[24];   // 0x60, FileGet(eFILETYPE_SPRNORM, 0, 1, 0xD6 + i)
	CModel * stats[7];        // 0xC0, FileGet(eFILETYPE_MAP, 0, 1, 0x18 + i)
	CModel * frame;           // 0xDC, FileGet(eFILETYPE_MAP, 0, 1, 0x17)
	float *               values;         // 0xE0, FileGet(eFILETYPE_MAP, 0, 3, 0): seven per cell
	CharSelectCell    cells[24];      // 0xE4
	RepeatTimer       repeat[10];     // by eREPEAT

	CCharacterSelectOverlay(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CCharacterSelectOverlay();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);

	// Execute and draw as in the Default state
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void InitCells();
	void ConfirmCharacter();
	void CancelSelect();
	void MoveCursorPrev();
	void MoveCursorNext();
	void ReadInput();
};

// Says whether the selection may be cancelled
void SetCancelAllowed(int allowed);

#endif
