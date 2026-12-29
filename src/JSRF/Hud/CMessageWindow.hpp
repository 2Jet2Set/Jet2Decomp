/* JSRF Decompilation: JSRF/Hud/CMessageWindow.hpp
CMessageWindow, a window with a text: it keeps a copy of the text, draws the sprite of its kind and has a
CTextBox write the text. The transmission windows CScrollingTransmission and CTextBoxTransmission derive from
it.
*/

#ifndef CMESSAGEWINDOW_HPP
#define CMESSAGEWINDOW_HPP

#include "../Event/Action.hpp"
#include "../Menu/CUncoveredPauseMenu.hpp" // CModel
#include "CTextBox.hpp" // CTextBox, TextLength
#include "CMessageWindowManager.hpp" // CMessageWindowManager
#include "../Menu/CCharacterIcon.hpp" // CCharacterIcon, made by the constructor for the type 0
#include "../../MUSASHI/MMatrix.hpp"

struct CMessageWindow : CActBase {
	enum {
		STATE_NEW,
		STATE_OPENS,
		STATE_RUNS,
		STATE_NEW_LINE,
		STATE_CLOSES,
		STATE_ENDS
	};

	// What the window and its text box tell each other
	enum {
		FLAG_LAST_LINE = 1 << 24, // the line that waits is the last
		FLAG_WAITS     = 1 << 25, // the line is shown
		FLAG_TURN_PAGE = 1 << 26, // asked of the text box, by RequestNextLine
		FLAG_END       = 1 << 27, // asked of the text box, by RequestEnd
		FLAG_NEW_LINE  = 1 << 28, // the text box has a new line
		FLAG_WRITE     = 1 << 29, // and may write it
		FLAG_ICON      = 1 << 30, // the icon of the character is there
		FLAG_DONE      = 1 << 31  // the text box is gone
	};

	char *            text;         // 0x44, copy of the text, made with TextLength
	CModel *  sprite;         // 0x48, FileGet(eFILETYPE_SPRNORM, 0, 1, 0 or 1)
	D3DVECTOR         position;     // 0x4C, g_spriteOrigins[1][0]
	BYTE              pad_0x58[0x64 - 0x58];
	UINT              state;        // 0x64
	UINT              counter;      // 0x68
	UINT              charDelay;    // 0x6C, constructor argument 6
	UINT              canSkip;      // 0x70, constructor argument 8
	int *             choices;      // 0x74, constructor argument 9, the choices of the text box
	UINT              buttonPrompt; // 0x78, id of the action that SetButtonPrompt made
	int               row;          // 0 to 5 the kind of the message box; the windows use it as the row
	UINT              flags;        // 0x80
	UINT              unused_0x84;
	eACTID            messageBox;   // 0x88, id of the message box
	int               iconCharacter; // constructor argument 5, the character of the icon

	CMessageWindow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, int iconCharacter, UINT charDelay, char * str, BOOL canSkip, int * choices);
	virtual ~CMessageWindow();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void RequestEnd();                                   // slot 16

	// Inline slots
	void Exec0Event()          { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void RequestNextLine();
	void SetButtonPrompt(int enabled);
};

#endif
