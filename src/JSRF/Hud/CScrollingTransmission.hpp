/* JSRF Decompilation: JSRF/Hud/CScrollingTransmission.hpp
CScrollingTransmission, a transmission window: it plays the sound or voice line of a row of the transmission
table and shows its text as a line that scrolls through a strip.
*/

#ifndef CSCROLLINGTRANSMISSION_HPP
#define CSCROLLINGTRANSMISSION_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "../Menu/CUncoveredPauseMenu.hpp" // CModel, drawTextNow
#include "../../MUSASHI/MMatrix.hpp"
#include "../Sound/CharacterSoundTables.hpp"
#include "CMessageWindow.hpp" // CMessageWindow
#include "../SharedTables.hpp"

// One row (0x14 bytes) of the transmission tables (g_djkTransmissionInfo, by language)
struct DJKTransmissionInfo {
	UINT   type;    // 0 a voice line, 1 a sound, 2 a voice line with the character's name, 3 that and the flags left
	UINT   index;   // sound class or voice line
	DWORD  soundBank;
	UINT   priority;
	char * text;
};
extern DJKTransmissionInfo * g_djkTransmissionInfo[5];


// The sound queue and voice lines (cdecl)
void StopVoiceLine();
void PauseVoiceLine(int paused);
UINT GetVoiceLine1State();
BOOL IsSoundOfBankPlaying(UINT id, UINT index);
void playVoiceLine(UINT voiceLineId);

struct CScrollingTransmission : CMessageWindow {
	CModel *    sprite;           // 0x90, FileGet(eFILETYPE_SPRNORM, 0, 1, 0xEE)
	UINT                state;          // 0x94
	UINT                unused_0x98;
	D3DVECTOR           position;       // 0x9C, g_spriteOrigins[1][0]
	UINT                count;          // 0xA8, how often t wrapped
	float               x;              // 0xAC
	float               y;              // 0xB0
	UINT                unused_0xB4;
	char *              text;           // 0xB8, copy of the text of the row
	UINT                priority;    // 0xBC, field 0xC of the row
	float               offsetY;        // 0xC0
	float               width;          // 0xC4, of the text + 475
	float               rate;           // 0xC8, 1 / FSat(width, 130, 260)
	float               t;              // 0xCC
	D3DRECT             view;           // 0xD0, viewport of the text
	int                 namePosition;           // 0xE0, 0, 1 or 2 from NamePosition
	int                 portrait;       // 0xE4, g_charPortraitIds[...]
	UINT                flagsLeft;
	int                 nextIndex;      // 0xEC, the row that RequestRow asks for
	UINT                nextPriority;   // 0xF0
	int                 nextCharacter;  // 0xF4
	UINT                nextFlagsLeft;        // 0xF8
	UINT                unused_0xFC;       // not used (the creator allocates 0x100 bytes)

	CScrollingTransmission(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, int row, int characterIndex, UINT flagsLeft); // 0x000FAB60
	virtual ~CScrollingTransmission();                                    // 0x000FA500, scalar deleting destructor 0x000FAD80
	virtual void Exec0Default();                                   // 0x000FADA0
	virtual void DrawListDefault(unsigned phase);                // 0x000FA580

	// Inline slots
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void RequestRow(int index, int character, UINT flagsLeft);
	UINT GetPriority();
	int  NamePosition(int index);
	float CopyRowText(int characterIndex);
};

#endif
