/* JSRF Decompilation: JSRF/Hud/CTextBoxTransmission.hpp
Declarations for the object at 0x000FB300 (see CTextBoxTransmission.cpp): the action
CTextBoxTransmission (vtable 0x001D1B20, 17 slots, 0xE4 bytes), a transmission window with the frame of the message window: it types the text of one entry of the transmission table of the language (DJKTransmissionInfo) in a text box (CTextBox) and plays its sound or voice line. It derives from CMessageWindow, like CScrollingTransmission; CMessageWindowManager makes this one during the story and that one after it.
*/

#ifndef CTEXTBOXTRANSMISSION_HPP
#define CTEXTBOXTRANSMISSION_HPP

#include "CScrollingTransmission.hpp" // DJKTransmissionInfo, the sound queue, CMessageWindow
#include "../Sound/CharacterSoundTables.hpp"

// More of the sound queue (cdecl)
BOOL StopSoundOfBank(UINT id, UINT index);
BOOL IsSoundPlaying(int handle);

struct CTextBoxTransmission : CMessageWindow {
	CModel *    sprite;           // 0x90, FileGet(eFILETYPE_SPRNORM, 0, 1, 0)
	UINT                state;          // 0x94
	UINT                unused_0x98;
	D3DVECTOR           position;       // 0x9C, g_spriteOrigins[1][0]
	UINT                pad_0xA8[3];
	char *              text;           // 0xB4, copy of the text of the row
	UINT                priority;       // 0xB8, field 0xC of the row
	UINT                namePosition;   // 0xBC, 0 to 2 from NamePosition
	int                 portrait;       // 0xC0, g_charPortraitIds[...]
	UINT                flagsLeft;      // 0xC4, constructor argument 7
	UINT                counter;        // 0xC8
	eACTID              messageBox;     // 0xCC, the message box that shows the text
	int                 nextIndex;      // 0xD0, the row that RequestRow asks for
	UINT                nextPriority;   // 0xD4
	int                 nextCharacter;  // 0xD8
	UINT                nextFlagsLeft;  // 0xDC
	int                 sound;          // 0xE0, the sound queued by playSound

	CTextBoxTransmission(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, int row, int characterIndex, UINT flagsLeft);    // 0x000FB870
	virtual ~CTextBoxTransmission();                                        // 0x000FB300, scalar deleting destructor 0x000FB9D0
	virtual void Exec0Default();                                   // 0x000FB9F0
	virtual void DrawListDefault(unsigned phase);                // 0x000FB380
	virtual void RequestEnd();                                   // slot 16, 0x000FB530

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
