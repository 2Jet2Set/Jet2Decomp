/* JSRF Decompilation: JSRF/Hud/CMessageWindowManager.hpp
CMessageWindowManager, which keeps the message windows (0 to 5) and the transmission window
(6), and the functions that the missions show them with.
*/

#ifndef CMESSAGEWINDOWMANAGER_HPP
#define CMESSAGEWINDOWMANAGER_HPP

#include "../Event/Action.hpp"
#include "../../MUSASHI/MMatrix.hpp"

// Two of the characters that speak (iconCharacter), by the places of their names in g_talkSpeakerNames
enum eSPEAKER {
	eSPEAKER_DJK    = 19,
	eSPEAKER_NOFACE = 44  // its name says that no face is shown
};

// What a message window (CMessageWindow) is asked to say while the previous one still ends
struct PendingMessage {
	int         iconCharacter;    // 0xDC
	UINT        charDelay;   // 0xE0
	char *      text;        // 0xE4, a copy
	BOOL        canSkip;    // 0xE8
	int *       choices;    // 0xEC
	UINT        unused_0x14;
};

// What Professor K says (playProfKClip), after the texts of g_djkTransmissionInfoEnglish and the mission's remarks.
// The numbers up to 0x60 are the rows of that table.
enum ePROFKCLIP {
	ePROFKCLIP_TEAMGOTBALL    = 4,    // the first player's
	ePROFKCLIP_OUTOFRACE      = 0xD,
	ePROFKCLIP_HANGON,                // "for 1 more minute!"
	ePROFKCLIP_LEADS,                 // "is kickin' butt and takin' names!!"
	ePROFKCLIP_TRAILS,                // "What're you doin'?!"
	ePROFKCLIP_FIRSTLAPOVER   = 0x12,
	ePROFKCLIP_LASTLAP        = 0x14,
	ePROFKCLIP_ONEONONE       = 0x18,
	ePROFKCLIP_SWEET,
	ePROFKCLIP_CRAZY,
	ePROFKCLIP_TIGHT,
	ePROFKCLIP_CRAZYAGAIN,
	ePROFKCLIP_GRINDCOMBO,
	ePROFKCLIP_GOODJOB,
	ePROFKCLIP_GETMOVING      = 0x2F,
	ePROFKCLIP_STANDALLDAY,
	ePROFKCLIP_NOTFINISHED,
	ePROFKCLIP_BATHROOM,
	ePROFKCLIP_DONEWITHAREA,
	ePROFKCLIP_SAYSAYONARA,
	ePROFKCLIP_GRAFFITISOUL   = 0x42,
	ePROFKCLIP_DONTLOOKGOOD,
	ePROFKCLIP_INTROUBLE,
	ePROFKCLIP_FLAMMABLE,
	ePROFKCLIP_FIREBALL,
	ePROFKCLIP_LAUGHS,
	ePROFKCLIP_UHOH,
	ePROFKCLIP_SAYONARA,
	ePROFKCLIP_GOTFLAG        = 0xA6,
	ePROFKCLIP_GOTBALL,
	ePROFKCLIP_BALLHITSGROUND = 0xAC
};

// The message windows (kind), by what their text stands on or where it is
enum eMESSAGEWINDOW {
	eMESSAGEWINDOW_BALLOON,       // of the character whose icon is beside it
	eMESSAGEWINDOW_BOARD,         // black letters at the top
	eMESSAGEWINDOW_CENTRE,
	eMESSAGEWINDOW_TOP,
	eMESSAGEWINDOW_BOTTOM,
	eMESSAGEWINDOW_BOTTOMCENTRED,
	eMESSAGEWINDOW_TRANSMISSION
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
	eACTID                            windows[7];     // 0xA4, by eMESSAGEWINDOW
	int                               pending[7];     // 0xC0, by kind: the kind if its entry waits, else -1
	PendingMessage   entries[7];     // 0xDC
	int                               textNumbers[5][16];    // 0x184, read by GetTextNumber
	DWORD                             unused_0x2C4[32];

	CMessageWindowManager(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CMessageWindowManager();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }

	void ShowTransmission(int row, int character, UINT flagsLeft, BOOL notInStory);
	void EndWindowOfKind(int kind);
	void DeleteWindows();
	void CloseSpeakerWindow(int iconCharacter);
	void WindowEnded(int kind);
	UINT WindowState(int kind);
	void ShowKindMessage(int kind, int iconCharacter, UINT charDelay, char * str, BOOL canSkip, int * choices);
};

void playProfKClip(UINT clipID, UINT character, UINT flagsLeft);
void EndWindow(int kind);
void ClearWindows();
void ReleaseSpeakerWindow(int iconCharacter);
void TurnPage(int kind);
int  GetWindowState(int kind);
inline UINT TextLength(char * text);
void MakeChoiceBox(int * answer, int * choice);
int GetTextNumber(int row, int index);

#endif
