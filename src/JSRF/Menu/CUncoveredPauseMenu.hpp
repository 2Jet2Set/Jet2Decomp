/* JSRF Decompilation: JSRF/Menu/CUncoveredPauseMenu.hpp
CUncoveredPauseMenu, a choice of three drawn with sprites and strings, and CPlayDemo, which plays the demos of
the title screen and the ending, with its camera CDemoCamera.
*/

#ifndef CUNCOVEREDPAUSEMENU_HPP
#define CUNCOVEREDPAUSEMENU_HPP

#include "../Mission/RacePathManager.hpp"  // RepeatTimer, CModel (CLensFlare.hpp)
#include "../../MUSASHI/MMatrix.hpp"

#include "../Mission/CMissionOverlay.hpp"

#include "CEndingPicturesParent.hpp"
#include "../Hud/HudLayout.hpp"


// By language
extern char ** g_uncoveredMenuTexts[5];
extern int g_texIndex;

float __fastcall Cos(int x);
int  DegreesToAngle(float degrees);
int  __fastcall ClampUnsigned(int x, int min, int max);
int  __fastcall LerpColour(int from, int to, float t);
float TextStringWidth(float scale, char * text);
void drawTextNow(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);
void showReconnectNAndStartAsActiveMessage(UINT controllerId);

struct CUncoveredPauseMenu : CDrawBase {
	enum {
		STATE_NEW,
		STATE_OPENS,
		STATE_FADES_IN,
		STATE_READS_INPUT,
		STATE_MOVES_SELECTION,
		STATE_FADES_OUT,
		STATE_CLOSES,
		STATE_WAITS_FOR_MESSAGE,
		STATE_ENDS
	};

	int              mode;          // 0x98
	CModel * sprites[4];      // 0x9C
	Motion *   anims[4];      // 0xAC
	UINT             alpha;         // 0xBC, of the text of the selection
	UINT             alphaNext;     // 0xC0, of the next one's
	float            frame;         // 0xC4
	D3DVECTOR        position;      // 0xC8
	int              selection;     // 0xD4
	int              selectionNext; // 0xD8
	float            fade;          // 0xDC, 0 to 1 while the selection changes
	int              highlight[3];  // 0xE0, by sprite, its alpha
	int              angle;         // 0xEC
	DWORD            state;         // 0xF0
	RepeatTimer  timers[10];    // 0xF4

	CUncoveredPauseMenu(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int mode);
	virtual ~CUncoveredPauseMenu();
	virtual void Exec0UncoveredPause();
	virtual void DrawListUncoveredPause(unsigned);

	BOOL ShowReconnectMessage();
	void ConfirmSelection();
	void GoBack();
	void SelectPrevious();
	void SelectNext();
	void ReadInput();
	void ReadAllControllers();
};

struct CameraAnim;

// Where the camera of a demo stands and looks
struct DemoCameraPose {
	D3DVECTOR eye;      // 0x00
	D3DVECTOR target;   // 0x0C
	DWORD     fov;        // the field of view, an angle
	int       roll;     // for LookAt
};
// DemoCamEntry::flags
enum eDEMOCAMFLAG {
	eDEMOCAMFLAG_ATPLAYER  = 1 <<  0, // stands where the player of its mode does
	eDEMOCAMFLAG_SHADOWS   = 1 <<  1,
	eDEMOCAMFLAG_TURNS     = 1 <<  2, // with that player
	eDEMOCAMFLAG_LOOKSATP1 = 1 <<  4, // at the middle of the players named
	eDEMOCAMFLAG_LOOKSATP2 = 1 <<  5,
	eDEMOCAMFLAG_LOOKSATP3 = 1 <<  6,
	eDEMOCAMFLAG_LOOKSATP4 = 1 <<  7,
	eDEMOCAMFLAG_REPEATS   = 1 <<  8  // its animation
};

// A part of the way of a demo's camera
struct DemoCamEntry {
	UINT             frames;   // 0x00, how long it lasts
	UINT             flags;    // 0x04, eDEMOCAMFLAG
	UINT             mode;     // 0x08, below 4: the player it is tied to
	CameraAnim *     keys;     // 0x0C, or NULL
	DemoCameraPose   pose;     // 0x10
};
// A part of a demo. The pointers are offsets from the start of the file until FileManager relocates them; the
// record of the input of a player lies behind its start.
struct DemoEntry {
	UINT                 frames;      // 0x00, how long the entry plays
	struct PlayerStart * players[4];  // 0x04, for eGLOBAL_KEYRECORD_BASE on
	DemoCamEntry *       cameras;     // 0x14
	UINT                 cameraCount; // 0x18
};
// A playdemo file (A:\Media\Ending\playdemo01.dat, A:\Media\Title\playdemoNN.dat)
struct DemoFile {
	UINT      count;
	DWORD     missionCode;   // 0x04, the mission's last two digits in the low byte, the chapter in the next
	int       charIds[4];    // 0x08, by player, ePLAYERCHARID + 1
	DemoEntry entries[1];    // 0x18
};
// A playdemo file as FileManager holds it
struct LoadedDemo {
	UINT        count;        // 0x00
	union {                   // 0x04
		DWORD   missionCode;
		BYTE    bytes[4];
	};
	int         charIds[4];   // 0x08
	DemoEntry * entries;      // 0x18
	DemoFile *  file;         // 0x1C
};

// The camera of a demo (vtable 0x001CCE70)
struct CDemoCamera : CDrawBase {
	DemoCamEntry * entries;
	DWORD     entryCount;
	DWORD     entry;
	DWORD     entryFrame;
	float     keyTime;     // the frame of the keys
	BOOL      ready;
	DemoCameraPose pose;

	CDemoCamera(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DemoCamEntry * entries, DWORD entryCount);
	virtual ~CDemoCamera();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
};

#include "CTitleScreenHost.hpp"

struct CPlayDemo : CActBase {
	UINT           index;   // 0x44
	UINT           timer;   // 0x48, frames left of the entry
	LoadedDemo *   file;    // 0x4C
	BOOL           first;   // 0x50
	BOOL           loading; // 0x54
	BOOL           waiting; // 0x58
	BOOL           faded;   // 0x5C

	CPlayDemo(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD unused);
	virtual ~CPlayDemo();
	virtual void Exec0Default();
};

void MissionCreate(UINT chapter, UINT idDigits34, BOOL loadOnly);
BOOL IsMissionLoaded();
BOOL setupMssnFromBin(BOOL loadBin);
void setMusic(int id, UINT fadeFrames);
UINT GetMusicState();

#endif
