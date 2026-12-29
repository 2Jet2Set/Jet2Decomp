/* JSRF Decompilation: JSRF/Hud/CMessageWindowManager.hpp
CMessageWindowManager, which keeps the message windows (0 to 5) and the transmission window
(6), and the functions that the missions show them with.
*/

#ifndef CMESSAGEWINDOWMANAGER_HPP
#define CMESSAGEWINDOWMANAGER_HPP

#include "../Event/Action.hpp"
#include "../../MUSASHI/MMatrix.hpp"

// What a message window (CMessageWindow) is asked to say while the previous one still ends
struct PendingMessage {
	int         iconCharacter;    // 0xDC, constructor argument 5 of the window
	UINT        charDelay;   // 0xE0
	char *      text;        // 0xE4, copy of the string
	BOOL        canSkip;    // 0xE8
	int *       choices;    // 0xEC
	UINT        unused_0x14;
};

// GetWindowState
enum eWINDOWSTATE {
	eWINDOWSTATE_NONE,
	eWINDOWSTATE_WAITS,    // the line is shown
	eWINDOWSTATE_WRITES,
	eWINDOWSTATE_WAITSLAST // the last line is shown
};

struct CMessageWindowManager : CDrawBase {
	UINT                              unused_0x98;
	UINT                              unused_0x9C;
	UINT                              unused_0xA0;
	eACTID                            windows[7];     // 0xA4, the window of each kind (6: the transmission window)
	int                               pending[7];     // 0xC0, the kind whose entry waits, or -1
	PendingMessage   entries[7];     // 0xDC
	int                               textNumbers[5][16];    // 0x184, read by GetTextNumber
	BYTE                              pad_0x2C4[0x344 - 0x2C4]; // CMissionManager allocates 0x344 bytes

	CMessageWindowManager(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CMessageWindowManager();
	virtual void DrawListDefault(unsigned phase);                // the same as CMissionOverlay::DrawListDefault

	// Inline slots
	void Exec0Event()          { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase);
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void ShowTransmission(int row, int character, UINT flagsLeft, BOOL notInStory);
	void EndWindowOfKind(int kind);
	void DeleteWindows();
	void CloseSpeakerWindow(int iconCharacter);
	void WindowEnded(int kind);
	UINT WindowState(int kind);
	void ShowKindMessage(int kind, int iconCharacter, UINT charDelay, char * str, BOOL canSkip, int * choices);
};

// Global functions of the same object (cdecl)
void playProfKClip(UINT clipID, UINT character, UINT flagsLeft);
void EndWindow(int kind);
void ClearWindows();
void ReleaseSpeakerWindow(int iconCharacter);
void TurnPage(int kind);
int  GetWindowState(int kind);
inline UINT TextLength(char * text);
void MakeChoiceBox(int * answer, int * choice);

#endif
