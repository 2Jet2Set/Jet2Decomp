/* JSRF Decompilation: JSRF/Mission/MissionWindowInterface.hpp
The functions that reach a CMissionWindow by its action id: one window for each player and one that they
share.
*/

#ifndef MISSIONWINDOWINTERFACE_HPP
#define MISSIONWINDOWINTERFACE_HPP

#include "CMissionWindow.hpp"   // CMissionWindow
#include "CMission.hpp"   // CMission, MissionStats, CmdArg

// What ShowWindowPopup shows, each with values of its own; also the row of g_textRowPositions
enum eWINDOWPOPUP {
	eWINDOWPOPUP_TRICKNAME,
	eWINDOWPOPUP_TRICKCOUNTER,
	eWINDOWPOPUP_COMBOSCORE,
	eWINDOWPOPUP_SOULNUMBER
};

// eWINDOWPOPUP_TRICKNAME: the tables of names, and the names of the last one
enum eTRICKNAME {
	eTRICKNAME_AIR          = -1,
	eTRICKNAME_FARSIDEGRIND,
	eTRICKNAME_GRIND,             // on the near side of the rail
	eTRICKNAME_GRINDTRICK,        // done on the rail
	eTRICKNAME_INVERT             // a trick on a halfpipe or a wall
};

enum eINVERTNAME {
	eINVERTNAME_INVERT,
	eINVERTNAME_ROCKNROLL,
	eINVERTNAME_WALLRIDE
};

enum eWINDOWCOUNTER {
	eWINDOWCOUNTER_COUNTDOWN,
	eWINDOWCOUNTER_NUMBERPAIR,
	eWINDOWCOUNTER_FINALLAP
};

// The figures of the mission: done and of all
enum eWINDOWFIGURES {
	eWINDOWFIGURES_TAGS,
	eWINDOWFIGURES_OBJECTS
};

// What to do with the target marker of a point; its animation runs fast while the query of the player hits the point
enum eWINDOWSPRITE {
	eWINDOWSPRITE_ADD,
	eWINDOWSPRITE_FAST,
	eWINDOWSPRITE_SLOW,
	eWINDOWSPRITE_REMOVE
};

// The clear screens, by what they show. The kinds 3, 4 and 6 are all YOU WIN with the total, 7 and 9 CLEARED with
// the time.
enum eCLEARSCREEN {
	eCLEARSCREEN_STAGEGRAFFITICLEARED  = 1,
	eCLEARSCREEN_CLEAREDANDTOTAL,
	eCLEARSCREEN_YOUWINRANKANDTOTAL    = 5,
	eCLEARSCREEN_TIMEUPANDTOTAL        = 8,
	eCLEARSCREEN_YOUWINANDTIME         = 10,
	eCLEARSCREEN_CLEARED,
	eCLEARSCREEN_GRAFFITICLEARED,
	eCLEARSCREEN_FINISHANDRANK,
	eCLEARSCREEN_YOUWINANDRANK,
	eCLEARSCREEN_YOUWINCLOSES,               // by itself
	eCLEARSCREEN_TAGCOUNTS,
	eCLEARSCREEN_FLAGCOUNTS,
	eCLEARSCREEN_STAGEGRAFFITICOMPLETE,
	eCLEARSCREEN_PERFECT,
	eCLEARSCREEN_YOUWIN,
	eCLEARSCREEN_FINISH
};

// The menus of a player who is out, by what they show
enum eENDMENU {
	eENDMENU_TIMEOVERCHOICE = 2,
	eENDMENU_YOULOSECHOICE,
	eENDMENU_DISCCHOICE,
	eENDMENU_GAMEOVERCLOSES,     // by itself
	eENDMENU_DISCCONTINUE,
	eENDMENU_YOULOSECLOSES,
	eENDMENU_GAMEOVER,
	eENDMENU_YOULOSEANDRANK,
	eENDMENU_RANK,
	eENDMENU_YOULOSE
};

void __cdecl SetWindowPartFlags(UINT ActID, UINT mask, int on);
void __cdecl SetWindowParts(UINT ActID, UINT mask, int make);
void __cdecl SetWindowExitName(UINT ActID, UINT entry, D3DVECTOR * point, int on);
void __cdecl SetWindowFlagMarker(UINT ActID, D3DVECTOR * point, int on);
void __cdecl MakeWindowCounter(UINT ActID, int part, int count, int total, int unused);
void __cdecl SetWindowMissionFigures(UINT ActID, UINT mode);
void __cdecl ShowWindowPopup(UINT ActID, UINT type, int first, int second, int third);
void __cdecl ShowWindowClearScreen(UINT ActID, UINT clearType);
void __cdecl ShowWindowMenu(UINT ActID, int kind);
int  __cdecl IsWindowClearScreenGone(UINT ActID);
int  __cdecl WindowMenuSelection(UINT windowID);
void __cdecl UpdatePlayerWindowSprite(UINT playerId, UINT key, UINT operation);
void __cdecl UpdateWindowSprite(UINT ActID, UINT key, D3DVECTOR * point, UINT operation);
void __cdecl StartWindowCanAnimation(UINT ActID);
void __cdecl AddWindowCans(UINT ActID, int count);
void __cdecl MakeWindowThrowOrFall(UINT ActID, int type, int modelKind, float throwAngle);
void __cdecl SetWindowItemRoulette(UINT ActID, int stop);
BOOL __cdecl IsWindowItemRouletteDone(UINT ActID);

// The commands of a mission that go through the windows and the overlay
union CmdArg;
void ShowPlayerCountdown(CmdArg * args);
void __cdecl SetPlayerDisc(CmdArg * args, int flag);
void ScriptShowOverlay(CmdArg * lpArg);
void __cdecl SetScreenElement(CmdArg * args, int flag);

#endif
