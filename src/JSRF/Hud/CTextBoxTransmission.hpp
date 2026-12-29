/* JSRF Decompilation: JSRF/Hud/CTextBoxTransmission.hpp
CTextBoxTransmission, a transmission window: it plays the sound or voice line of a row of the transmission
table and has a CTextBox write its text.
*/

#ifndef CTEXTBOXTRANSMISSION_HPP
#define CTEXTBOXTRANSMISSION_HPP

#include "CScrollingTransmission.hpp" // DJKTransmissionInfo, the sound queue, CMessageWindow
#include "../Sound/CharacterSoundTables.hpp"

// More of the sound queue (cdecl)
BOOL StopSoundOfBank(UINT id, UINT index);
BOOL IsSoundPlaying(int handle);

struct CTextBoxTransmission : CMessageWindow {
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

	CModel *    sprite;           // 0x90, FileGet(eFILETYPE_SPRNORM, 0, 1, 0)
	UINT                state;          // 0x94
	UINT                unused_0x98;
	D3DVECTOR           position;       // 0x9C, g_spriteOrigins[1][0]
	UINT                pad_0xA8[3];
	char *              text;           // 0xB4, copy of the text of the row
	UINT                priority;       // 0xB8, field 0xC of the row
	UINT                namePosition;   // 0xBC
	int                 portrait;       // 0xC0, g_charPortraitIds[...]
	UINT                flagsLeft;      // 0xC4, constructor argument 7
	UINT                counter;        // 0xC8
	eACTID              messageBox;     // 0xCC, the message box that shows the text
	int                 nextIndex;      // 0xD0, the row that RequestRow asks for
	UINT                nextPriority;   // 0xD4
	int                 nextCharacter;  // 0xD8
	UINT                nextFlagsLeft;  // 0xDC
	int                 sound;          // 0xE0, the sound queued by playSound

	CTextBoxTransmission(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, int row, int characterIndex, UINT flagsLeft);
	virtual ~CTextBoxTransmission();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void RequestEnd();

	// Inline slots
	void Exec0Event()          { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void RequestRow(int index, int character, UINT flagsLeft);
	UINT GetPriority();
	int  NamePosition(int index);
	void CopyRowText(int characterIndex);
};

#endif
