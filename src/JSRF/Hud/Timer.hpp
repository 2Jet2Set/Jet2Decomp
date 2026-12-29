/* JSRF Decompilation: JSRF/Hud/Timer.hpp
Timer, the message box CMessageBox with ShowMessage, and the portals of a stage (Portal).
*/

#ifndef TIMER_HPP
#define TIMER_HPP

#include "../Event/Action.hpp"
#include "../Mission/RacePathManager.hpp" // SegmentRecord, TrianglePlane, ioMessages, g_activeController
#include "../Menu/CUncoveredPauseMenu.hpp" // CModel, drawTextNow, TextStringWidth
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>
#include "../Actor/CSysPortalManager.hpp"
#include "../SharedTables.hpp"

// Timer (data type CTimer, vtable 0x001CC620, global g_timer): the performance counter frequency
struct Timer {
	DWORD         unused_0x04;
	LARGE_INTEGER frequency; // 0x08, set by initPerformanceCounter

	Timer();
	virtual ~Timer();

	void calculateElapsedTime(LARGE_INTEGER * out, LARGE_INTEGER start, LARGE_INTEGER end);
};
extern Timer g_timer;

// A message box made by ShowMessage (vtable 0x001CC660)
struct CMessageBox : CDrawBase {
	UINT             flags;      // 0x98
	int              controller; // 0x9C, -1: any controller dismisses
	char *           message;    // 0xA0
	CModel * sprites[3];   // 0xA4, FileGet(eFILETYPE_SPRNORM, 0, 1, 0xFA, 0x69, 0x6A)
	Motion *   anim;       // 0xB0, FileGet(eFILETYPE_SPRNORM, 0, 2, 0x11)
	float            frame;      // 0xB4
	int              timeout;    // 0xB8, frames, -1: none
	D3DVECTOR        position;   // 0xBC
	int              state;      // 0xC8
	int              timer;      // 0xCC

	CMessageBox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, char * message, int timeout, UINT flags, int controller);
	virtual ~CMessageBox();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void Exec0CoveredPause();
	virtual void DrawListCoveredPause(unsigned phase);
	virtual void Exec0FreezeCam();
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void Exec0UncoveredPause();
	virtual void DrawListUncoveredPause(unsigned phase);

	void CheckAnyPadInput();
	void CheckOwnerPadInput();
	void setMessage(char * msg, int timeout, UINT flags, int controller);
};

// eGLOBAL_SAVELOADERR, set by CheckSaveIntegrity
enum eSAVELOADERR {
	eSAVELOADERR_NONE,
	eSAVELOADERR_NOSPACE,
	eSAVELOADERR_DAMAGED
};

BOOL IsMessageBoxAbsent();
void ShowMessage(char * msg, int timeout, DWORD flags, int controller);
void showInsufficientMemory(int controller);
void showUnableToLoadGraffiti(int controller);
void showReconnectNMessage(UINT controllerId);
void showReconnectNAndStartMessage(UINT controllerId);
void showReconnectNAndStartAsActiveMessage(UINT controllerId);
void showReconnectControllerMessage();
void showCharacterJoinMessage(int character, int controller);
void ShowProblemWithDisc();

// A portal (0x74 bytes): two planes and the position it leads to
struct Portal {
	TrianglePlane   a;           // 0x00
	TrianglePlane   b;           // 0x30
	D3DVECTOR       destination; // 0x60
	Portal * *  prevNext;    // 0x6C
	Portal *    next;        // 0x70
};

#include "../Actor/PortalMember.hpp"
extern CSysPortalManager g_PortalManager;

// Dot product (fastcall)
float __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);


#endif
