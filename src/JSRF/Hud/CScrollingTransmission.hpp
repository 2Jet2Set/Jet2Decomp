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

// What a transmission plays (DJKTransmissionInfo::type)
enum eTRANSMISSION {
	eTRANSMISSION_VOICE,
	eTRANSMISSION_SOUND,
	eTRANSMISSION_NAME,     // a voice line with the name of the character
	eTRANSMISSION_FLAGSLEFT // that and the flags left
};

// One row (0x14 bytes) of the transmission tables (g_djkTransmissionInfo, by language)
struct DJKTransmissionInfo {
	UINT   type;    // eTRANSMISSION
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
	enum {
		STATE_NEW,
		STATE_LOADS,        // the voice line
		STATE_STARTS,
		STATE_FIRST_SOUND,
		STATE_SECOND_SOUND, // the name and the voice line follow each other
		STATE_WAITS,        // for the text
		STATE_LEAVES,       // another row is asked for
		STATE_NEXT_ROW,
		STATE_ENDS
	};

	// Where the name of the character stands in the text (NamePosition)
	enum {
		NAME_NONE,
		NAME_FIRST_HALF,
		NAME_SECOND_HALF
	};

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
	int                 namePosition;           // 0xE0
	int                 portrait;       // 0xE4, g_charPortraitIds[...]
	UINT                flagsLeft;
	int                 nextIndex;      // 0xEC, the row that RequestRow asks for
	UINT                nextPriority;   // 0xF0
	int                 nextCharacter;  // 0xF4
	UINT                nextFlagsLeft;        // 0xF8
	UINT                unused_0xFC;       // not used (the creator allocates 0x100 bytes)

	CScrollingTransmission(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, int row, int characterIndex, UINT flagsLeft);
	virtual ~CScrollingTransmission();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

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
