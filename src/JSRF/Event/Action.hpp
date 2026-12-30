/* JSRF Decompilation: JSRF/Event/Action.hpp
The base classes of everything the game runs and draws, CActMan that runs them, and the ids and flags they
have.
*/

#ifndef ACTION_HPP
#define ACTION_HPP

#include <stddef.h>
#include <xtl.h>
#include "../../MUSASHI/SGraphicsPerformanceCounters.hpp"

// Each lets go of what p has and clears p.
#define SAFE_DELETE(p)       { if ((p) != NULL) { delete (p); (p) = NULL; } }
#define SAFE_DELETE_ARRAY(p) { if ((p) != NULL) { delete[] (p); (p) = NULL; } }
#define SAFE_RELEASE(p)      { if ((p) != NULL) { (p)->Release(); (p) = NULL; } }
#define SAFE_FREE(p)         { if ((p) != NULL) { VirtualFree((p), 0, MEM_RELEASE); (p) = NULL; } }

#define ACTID_CNT 7668
#define GLOBAL_CNT 461

// OPAQUE1 to SHADOW2 are the passes over the draw list the object is drawn in, for each camera (g_drawFuncArgs). There are
// three layers: the first shadows fall on what is drawn before them, layer 1, the second on layers 1 and 2.
enum eACTFLAG {
	eACTFLAG_NONE             = 0,
	eACTFLAG_CAMERA           = 1 <<  0,
	eACTFLAG_NODRAWLIST       = 1 <<  1, // a camera that draws only its children
	eACTFLAG_OPAQUE1          = 1 <<  2,
	eACTFLAG_BLENDED1         = 1 <<  3,
	eACTFLAG_SORTED1          = 1 <<  4, // blended, the farthest first
	eACTFLAG_AFTERSORTED1     = 1 <<  5, // blended
	eACTFLAG_OPAQUE2          = 1 <<  6,
	eACTFLAG_BLENDED2         = 1 <<  7,
	eACTFLAG_SORTED2          = 1 <<  8,
	eACTFLAG_AFTERSORTED2     = 1 <<  9,
	eACTFLAG_OPAQUE3          = 1 << 10,
	eACTFLAG_BLENDED3         = 1 << 11,
	eACTFLAG_SORTED3          = 1 << 12,
	eACTFLAG_AFTERSORTED3     = 1 << 13,
	eACTFLAG_SHADOW1          = 1 << 14, // casts a shadow on layer 1
	eACTFLAG_SHADOW2          = 1 << 15, // casts one on layers 1 and 2
	eACTFLAG_DRAWLAST         = 1 << 16,
	eACTFLAG_DRAWAFTERCAMERAS = 1 << 17, // drawn once, when all the cameras are done
	eACTFLAG_DRAWEARLY        = 1 << 18,
	eACTFLAG_PORTALCOPY       = 1 << 19, // drawn a second time, moved by its m_vPortalOffset
	eACTFLAG_CAMERAPORTALCOPY = 1 << 20, // a camera that draws the list a second time, moved by its m_vPortalOffset
	eACTFLAG_NOPORTALCOPY     = 1 << 21, // left out that second time
	eACTFLAG_DRAWFIRST        = 1 << 22,
	eACTFLAG_REFLECTED        = 1 << 23, // drawn by the cameras with DRAWFIRST too
	eACTFLAG_CAMERACHILD      = 1 << 30,
	eACTFLAG_DELETE           = 1 << 31
};

// The argument of the DrawList methods. The trees of a camera and the objects with DRAWAFTERCAMERAS are drawn with 0.
enum eDRAWPHASE {
	eDRAWPHASE_OPAQUE1,
	eDRAWPHASE_BLENDED1,
	eDRAWPHASE_DEPTH1,       // sets m_fZ for the sort
	eDRAWPHASE_SORTED1,
	eDRAWPHASE_AFTERSORTED1,
	eDRAWPHASE_OPAQUE2,
	eDRAWPHASE_BLENDED2,
	eDRAWPHASE_DEPTH2,
	eDRAWPHASE_SORTED2,
	eDRAWPHASE_AFTERSORTED2,
	eDRAWPHASE_OPAQUE3,
	eDRAWPHASE_BLENDED3,
	eDRAWPHASE_DEPTH3,
	eDRAWPHASE_SORTED3,
	eDRAWPHASE_AFTERSORTED3,
	eDRAWPHASE_SHADOWINCR1,  // the shadow's volume, counted into the stencil
	eDRAWPHASE_SHADOWDECR1,  // and its other side, counted out of it
	eDRAWPHASE_SHADOWINCR2,
	eDRAWPHASE_SHADOWDECR2,
	eDRAWPHASE_CAMERA,       // a camera, before what it shows
	eDRAWPHASE_AFTERCAMERA   // and after it
};

// The ids of the actions, their places in CActMan::m_lpActTbl
enum eACTID {
	eACTID_NOTINDEXED                      = 0xFFFFFFFF, // without a place
	eACTID_ACTSEQUENCE                     = 0x0000,

	eACTID_STARTUP                   = 0x0001,
	eACTID_PLAYDEMO                 = 0x0002,
	eACTID_DEMOCAMERA                     = 0x0003,
	eACTID_SOUNDMANAGER                    = 0x0004,
	eACTID_ADXSTREAMMANAGER                = 0x0005,
	eACTID_FADEMANAGER                     = 0x0006,

	eACTID_FILEMANAGER                     = 0x0007,
	eACTID_MISSIONMANAGER                  = 0x0008,
	eACTID_MISSION                         = 0x0009,
	eACTID_NEXTMISSION                     = 0x000A,
	eACTID_PLAYERSLOTS         = 0x000B,
	eACTID_PLAYERINPUT_MIN             = 0x000C,
	eACTID_PLAYERINPUT_MAX             = 0x002B,
	eACTID_PLAYER_MIN                      = 0x002C,
	eACTID_PLAYER_MAX                      = 0x004B,
	eACTID_PLAYERCAMERA_MIN                = 0x004C,
	eACTID_PLAYERCAMERA_MAX                = 0x004F,

	eACTID_BALL                            = 0x0050,
	eACTID_BALLRIBBON_MIN                  = 0x0051,
	eACTID_BALLRIBBON_MAX                  = 0x00D1,
	eACTID_MISSIONCHILD_MIN                = 0x00D2,
	eACTID_MISSIONCHILD_MAX                = 0x00E6,
	eACTID_LIGHTINGACTION        = 0x00E7,
	eACTID_EFFECTMANAGER        = 0x00E8,
	eACTID_STAGESOUNDQUEUE        = 0x00E9,
	eACTID_SOUNDSOURCES        = 0x00EA,

	eACTID_STAGEOBJECTMANAGER              = 0x00EB,
	eACTID_STAGEOBJECT_MIN                 = 0x00EC,
	eACTID_STAGEOBJECT_MAX                 = 0x10EC,
	eACTID_STAGEOBJECTSET_MIN        = 0x10EE,
	eACTID_STAGEOBJECTSET_MAX        = 0x10F8,
	eACTID_CARGROUP_MIN                    = 0x10F9,
	eACTID_CARGROUP_MAX                    = 0x115D,
	eACTID_MISSIONWINDOW_MIN         = 0x115E,
	eACTID_MISSIONWINDOW_MAX         = 0x1162,
	eACTID_MISSIONOVERLAY      = 0x1163,

	eACTID_SCREENBARS                      = 0x1164,
	eACTID_MESSAGEWINDOWMANAGER      = 0x1165,
	eACTID_TEXTRENDERER                    = 0x1166,

	eACTID_PAUSESCREEN                     = 0x1167,
	eACTID_MISSIONSTARTWINDOW                     = 0x1168,
	eACTID_MISSIONWINDOWPART21_MIN         = 0x116A,
	eACTID_MISSIONWINDOWPART21_MAX         = 0x117A,
	eACTID_MISSIONWINDOWPART23_MIN         = 0x117B,
	eACTID_MISSIONWINDOWPART23_MAX         = 0x118B,
	eACTID_MISSIONWINDOWPART20_MIN         = 0x118C,
	eACTID_MISSIONWINDOWPART20_MAX         = 0x119C,
	eACTID_MISSIONWINDOWPART22_MIN         = 0x119D,
	eACTID_MISSIONWINDOWPART22_MAX         = 0x11AD,
	eACTID_MISSIONWINDOWSPRITE_MIN         = 0x11AE,
	eACTID_MISSIONWINDOWSPRITE_MAX         = 0x11BE,
	eACTID_MISSIONWINDOWPART17_MIN         = 0x11BF,
	eACTID_MISSIONWINDOWPART17_MAX         = 0x11CF,
	eACTID_MISSIONWINDOWPART12_MIN         = 0x11D0,
	eACTID_MISSIONWINDOWPART12_MAX         = 0x11E0,
	eACTID_MISSIONWINDOWPART16_MIN         = 0x11E1,
	eACTID_MISSIONWINDOWPART16_MAX         = 0x11E5,
	eACTID_MISSIONWINDOWPART18_MIN     = 0x11E6,
	eACTID_MISSIONWINDOWPART18_MAX     = 0x11F6,
	eACTID_MISSIONWINDOWPART19_MIN              = 0x11F7,

	eACTID_MISSIONWINDOWPART19_MAX              = 0x1207,
	eACTID_MISSIONOVERLAYCHILD_MIN     = 0x1208,
	eACTID_MISSIONOVERLAYCHILD_MAX     = 0x1288,

	eACTID_FULLSCREENVIEW                  = 0x1289,
	eACTID_ROBOYMENUFULL                   = 0x128A,

	eACTID_MENUCHILD_MIN             = 0x128B,
	eACTID_MENUCHILD_MAX             = 0x12AB,
	eACTID_CHARACTERSELECT                 = 0x12AC,

	eACTID_CHARPREVIEWTEXTURE              = 0x12AD,
	eACTID_CHARPREVIEWVIEW                 = 0x12AE,
	eACTID_SAVEMENU                        = 0x12AF,

	eACTID_MESSAGEBOX                      = 0x12B0,
	eACTID_MISSIONOBJECTMANAGER      = 0x12B1,

	eACTID_MISSIONOBJECT_MIN               = 0x12B2,
	eACTID_MISSIONOBJECT_MAX               = 0x13B2,
	eACTID_EFFECT_MIN                      = 0x13B3,
	eACTID_EFFECT_MAX                      = 0x15B3,
	eACTID_PICKUP_MIN           = 0x15B4,
	eACTID_PICKUP_MAX           = 0x19B4,
	eACTID_FLAGLIST                        = 0x19B5,
	eACTID_TAG_MIN = 0x19B6,
	eACTID_TAG_MAX = 0x1DB6,

	eACTID_TALKCHAR_MIN                    = 0x1DB7,
	eACTID_TALKCHAR_MAX                    = 0x1DD7,
	eACTID_TITLESCREENHOST                 = 0x1DD8,
	eACTID_TITLESCREEN                     = 0x1DD9,
	eACTID_LOGOS                           = 0x1DDA,
	eACTID_EVENT                           = 0x1DDB,
	eACTID_EVENTCAMERA                     = 0x1DDC,
	eACTID_EVENTPLAYER                     = 0x1DDD,

	eACTID_TALKEVENT                       = 0x1DDE,
	eACTID_COPSPAWNVIEW                    = 0x1DDF,

	eACTID_GRAFFITIMENU                    = 0x1DE2,

	eACTID_GRAFFITIPICKER                  = 0x1DE3,
	eACTID_GRAFFITICREATOR               = 0x1DE4,
	eACTID_GRAFFITITAGBOARD                = 0x1DE5,
	eACTID_GRAFFITICAMERA                  = 0x1DE6,
	eACTID_VERSUSTAGSELECT                 = 0x1DE7,
	eACTID_VERSUSMODESELECT                = 0x1DE9,
	eACTID_VERSUSMENU                    = 0x1DEB,

	eACTID_VERSUSCAMERA                    = 0x1DEC,
	eACTID_ENDINGPICTURESPARENT            = 0x1DED,
	eACTID_ENDINGPICTURES                  = 0x1DEE,
	eACTID_LOADINGSCREEN                   = 0x1DEF,

	eACTID_CACHEBUILDER                    = 0x1DF1,

	eACTID_FILELOADER                  = 0x1DF3,

	eACTID_CNT                             = 0x1DF4
};

// Deletes an action and all below it
#define DELETE_ACTION(action) \
	(action)->SetDelete(action); \
	(action)->SetDeleteChild((action)->m_lpChild)

// An action: something that runs and may be drawn in each frame. The actions form a tree.
struct CActBase {
	eACTFLAG m_ActFlag;
	eACTID   m_ActID;

	DWORD    m_dwDrawChildMask;
	float    m_fZ;
	DWORD    m_dwZSort; // from m_fZ, or a fixed number for a camera
	D3DVECTOR m_vPortalOffset;

	CActBase * m_lpParent;
	CActBase * m_lpChild;
	CActBase * m_lpSiblingBefore;
	CActBase * m_lpSiblingNext;

	// The list it is drawn from
	CActBase *     m_lpDrawNext;
	CActBase * *   m_lplpDrawBeforePtr;
	CActBase * * * m_lplplpDrawLastPtr;

	CActBase * m_lpZSort;

	virtual ~CActBase();

	void recursiveExec0Default();
	void drawManyDefault(
		eACTFLAG flagFilterAny1,
		int      drawArg1,
		int      drawArg2,
		eACTFLAG flagFilterAll,
		unsigned otherBitfieldFilterAny,
		eACTFLAG flagFilterNone,
		eACTFLAG flagFilterAny2
	);
	void drawLateTreeDefault();
	void drawEarlyTreeDefault();

	int GetFadeInView(float * out);

	void recursiveExec0Event();
	void drawManyEvent(
		eACTFLAG flagFilterAny1,
		int      drawArg1,
		int      drawArg2,
		eACTFLAG flagFilterAll,
		unsigned otherBitfieldFilterAny,
		eACTFLAG flagFilterNone,
		eACTFLAG flagFilterAny2
	);
	void drawLateTreeEvent();
	void drawEarlyTreeEvent();

	void recursiveExec0CoveredPause();
	void drawManyCoveredPause(
		eACTFLAG flagFilterAny1,
		int      drawArg1,
		int      drawArg2,
		eACTFLAG flagFilterAll,
		unsigned otherBitfieldFilterAny,
		eACTFLAG flagFilterNone,
		eACTFLAG flagFilterAny2
	);
	void drawLateTreeCoveredPause();
	void drawEarlyTreeCoveredPause();

	void recursiveExec0FreezeCam();
	void drawManyFreezeCam(
		eACTFLAG flagFilterAny1,
		int      drawArg1,
		int      drawArg2,
		eACTFLAG flagFilterAll,
		unsigned otherBitfieldFilterAny,
		eACTFLAG flagFilterNone,
		eACTFLAG flagFilterAny2
	);
	void drawLateTreeFreezeCam();
	void drawEarlyTreeFreezeCam();

	void recursiveExec0UncoveredPause();
	void drawManyUncoveredPause(
		eACTFLAG flagFilterAny1,
		int      drawArg1,
		int      drawArg2,
		eACTFLAG flagFilterAll,
		unsigned otherBitfieldFilterAny,
		eACTFLAG flagFilterNone,
		eACTFLAG flagFilterAny2
	);
	void drawLateTreeUncoveredPause();
	void drawEarlyTreeUncoveredPause();

	void       appendSibling(CActBase * lpSibling, CActBase * lpParent);
	void       deleteActionChild(CActBase * lpChild);
	CActBase * getParentAction();

	void SetDelete(CActBase * lpAct);
	void SetDeleteChild(CActBase * lpChild);

	// Each frame calls one of these trios, by the state of the game: Exec0 of all actions, Exec1 of all, and
	// then DrawList for each pass (eDRAWPHASE) that the action is in.
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned);

	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned);

	virtual void Exec0CoveredPause();
	virtual void Exec1CoveredPause();
	virtual void DrawListCoveredPause(unsigned);

	virtual void Exec0FreezeCam();
	virtual void Exec1FreezeCam();
	virtual void DrawListFreezeCam(unsigned);

	virtual void Exec0UncoveredPause();
	virtual void Exec1UncoveredPause();
	virtual void DrawListUncoveredPause(unsigned);

	void recursiveExec1Default();
	void recursiveExec1Event();
	void recursiveExec1CoveredPause();
	void recursiveExec1FreezeCam();
	void recursiveExec1UncoveredPause();

	void insertActionTree(CActBase * lpParent);

	CActBase(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
};

// An action that shows the ones below it: a camera
struct CDrawBase : CActBase {
	D3DVECTOR cameraPosition;
	D3DVECTOR lastCameraPosition;
	D3DVECTOR cameraTarget;
	D3DVECTOR lastCameraTarget;
	unsigned cameraFov;
	unsigned lastCameraFov;
	unsigned cameraRoll;
	unsigned lastCameraRoll;
	D3DRECT  m_Viewport;
	eACTID   m_ViewIndex;

	void SaveLastCamera();
	CDrawBase(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
};

// The base class of CPlayer
struct CPlayerBase : CActBase {
	unsigned unused_0x44;
	unsigned unused_0x48;

	CPlayerBase(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
};

enum eDRAWMODE {
	eDRAWMODE_YES,
	eDRAWMODE_WAITVBLANK,
	eDRAWMODE_NO
};

// What the mission manager does first
enum eMISSIONMODE {
	eMISSIONMODE_GAME,
	eMISSIONMODE_DEMO,
	eMISSIONMODE_KEYRECORDER,       // its menu
	eMISSIONMODE_KEYRECORDERMISSION // and the mission it records
};

// How the Roboy menu is left
enum eROBOYEXIT {
	eROBOYEXIT_CLOSED,
	eROBOYEXIT_MENU,            // for what the page of the menu shows
	eROBOYEXIT_CHARACTERSELECT,
	eROBOYEXIT_TUTORIAL
};

enum eGLOBAL {
	eGLOBAL_NEXTSEQUENCEMETHOD             =   0,
	eGLOBAL_KEYRECORDSSET                  =   1, // by the play demo; nothing reads it
	eGLOBAL_CHAPTER                        =   2,
	eGLOBAL_MISSIONDIGITS34                =   3,
	eGLOBAL_NEXTMISSIONDIGITS34            =   4,
	eGLOBAL_MENUSELECTEDCHAPTER            =   5,
	eGLOBAL_MENUSELECTEDMISSIONDIGITS34    =   6,

	eGLOBAL_DEMO                           =   8, // number of the playdemo file
	eGLOBAL_DEMOWITHOUTTITLE               =   9,
	eGLOBAL_NOLOADINGSCREEN                =  10,
	eGLOBAL_MISSIONMODE                    =  11, // eMISSIONMODE
	eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED =  12,
	eGLOBAL_CHARID_P1                      =  13,
	eGLOBAL_CHARID_P2                      =  14,
	eGLOBAL_CHARID_P3                      =  15,
	eGLOBAL_CHARID_P4                      =  16,

	// One for each of the 32 slots of CPlayerSlots
	eGLOBAL_CHARID_BASE                    =  45,
	eGLOBAL_SPAWNPOSINDEX_BASE             =  77,
	eGLOBAL_SPAWNPOSINDEX_MAX              = 108,
	eGLOBAL_PLAYERSTART_BASE               = 109,
	eGLOBAL_PLAYERSTART_MAX                = 140,
	eGLOBAL_ENDPOS                         = 141,
	eGLOBAL_ENDPOS_MAX                     = 172,
	eGLOBAL_CONTROLLER_BASE                = 173,
	eGLOBAL_CONTROLLER_MAX                 = 204,
	eGLOBAL_VICTORYDANCE_BASE              = 205,
	eGLOBAL_VICTORYDANCE_MAX               = 236,
	eGLOBAL_CAMERAANIMATION_BASE           = 237, // -1 for none
	eGLOBAL_TEAM_BASE                      = 269,
	eGLOBAL_BACKTAG_BASE                   = 301, // whether the player has a tag on the back

	eGLOBAL_KEYRECORD_BASE                 = 333, // a PlayerStart for each player of a recording
	eGLOBAL_KEYRECORD_MAX                  = 336,
	eGLOBAL_STAMINA_BASE                   = 337, // by the character
	eGLOBAL_STAMINA_MAX                    = 368,

	eGLOBAL_SAVEDCANCOUNT                  = 370,
	eGLOBAL_DIALOGUEANIMATION_BASE         = 371,

	eGLOBAL_TALKPARTMODEL0                 = 403, // the parts that a talking player shows, -1 for its own
	eGLOBAL_TALKPARTMODEL1                 = 404,
	eGLOBAL_TALKPARTMODEL2                 = 405,
	eGLOBAL_TALKCUE                        = 406, // a sound for the talking player, -1 for none
	eGLOBAL_HIDETALKINGPLAYER              = 407,
	eGLOBAL_TAGSPAWNPOSINDEX               = 408,
	eGLOBAL_NEXTDIRECTORSWITCHERFUNC2      = 409,
	eGLOBAL_FREEMARK                       = 410,
	eGLOBAL_RESTARTMISSION                 = 411,
	eGLOBAL_RETURNTOVERSUSMENU             = 412,
	eGLOBAL_RETURNTOTITLE                  = 413,
	eGLOBAL_MISSIONFLAGS1                  = 414,
	eGLOBAL_PICKUPRESPAWNSECONDS           = 415,
	eGLOBAL_LAPCOUNT                       = 416,
	eGLOBAL_PAUSEMENUCLOSED                = 417,
	eGLOBAL_ROBOYMENUCLOSED                = 418,
	eGLOBAL_ROBOYPAGE                      = 419, // where the Roboy menu opens
	eGLOBAL_ROBOYSELECTION                 = 420,

	eGLOBAL_OPENGRAFFITIMENU               = 423,
	eGLOBAL_GARAGEINDEX                    = 424,
	eGLOBAL_ROBOYINGARAGE                  = 425,
	eGLOBAL_ROBOYEXITTYPE                  = 426,
	eGLOBAL_GARAGETOTITLE                  = 427, // 1: the garage 1 leads to the title; nothing sets it
	eGLOBAL_SELECTEDCHARID                 = 428, // in the pause menu; in the character select the cursor's cell
	eGLOBAL_CHARACTERLOADING               = 429,
	eGLOBAL_CHANGECHARACTER                = 430,
	eGLOBAL_CHARACTERSELECTRESULT          = 431, // eCHARACTERSELECTRESULT
	eGLOBAL_CHARACTERSELECTCANCEL          = 432, // whether it may be cancelled
	eGLOBAL_GAMELOADED                     = 433,
	eGLOBAL_SAVELOADERR                    = 434,
	eGLOBAL_PAUSEMENUFLAGS                 = 435,
	eGLOBAL_COUNTDOWN                      = 436, // 1 while the players wait for the start
	eGLOBAL_VERSUSKIND                     = 437,
	eGLOBAL_VERSUSGAME                     = 438,
	eGLOBAL_VERSUSMISSION                  = 439, // from 1
	eGLOBAL_VERSUSPLAYERS                  = 440,
	eGLOBAL_VERSUSCHARACTERS               = 441, // the players and, in a practice, their partners; nothing reads it
	eGLOBAL_VERSUSTEAMS                    = 442,
	eGLOBAL_VERSUSLEFT                     = 443, // 1 unless a mission starts
	eGLOBAL_VERSUSNUMBER_PAD1              = 444, // number of the player, -1 for none
	eGLOBAL_VERSUSNUMBER_PAD2              = 445,
	eGLOBAL_VERSUSNUMBER_PAD3              = 446,
	eGLOBAL_VERSUSNUMBER_PAD4              = 447,
	eGLOBAL_VERSUSSTARTS_PAD1              = 448, // whether the pad has a player when the game starts
	eGLOBAL_VERSUSSTARTS_PAD2              = 449,
	eGLOBAL_VERSUSSTARTS_PAD3              = 450,
	eGLOBAL_VERSUSSTARTS_PAD4              = 451,

	eGLOBAL_MARKDEFAULTLOADED              = 453,
	eGLOBAL_TAGHARDDISK                    = 454, // where SaveThread saves the tag
	eGLOBAL_TAGCELL                        = 455,
	eGLOBAL_TAGSCANDONE                    = 456,
	eGLOBAL_TAGSAVEDONE                    = 457,

	eGLOBAL_ISENDING                       = 459,
	eGLOBAL_TITLEMENUSELECTION             = 460,
	eGLOBAL_CNT                            = 461
};

struct CActMan {
	char         unused_0x04[4];
	unsigned     m_musashiWindow;
	unsigned *   m_musashiInstance;
	HRESULT      m_InitState;
	unsigned     unused_0x14;
	BOOL         m_bDrawProfilingInfo;
	int          m_bDrawShadows;
	BOOL         m_bLogosStarted;
	BOOL         m_bFatal;

	D3DCOLOR     m_Color;
	D3DCOLOR     m_AmbientColor;
	D3DCOLOR     m_ShadowColor;
	D3DCOLOR     m_BgColor;
	D3DCOLOR     m_BgColorFallback;
	BOOL         m_bUseFallbackBgColor;

	// The state of the game; the first that is set counts, in this order
	BOOL         m_bCoveredPause;   // the menu that hides the game
	BOOL         m_bEvent;          // a cut scene
	BOOL         m_bFreezeCam;      // a view that stops the game
	BOOL         m_bUncoveredPause; // the pause, and the start of a mission

	BOOL         m_bCoveredPauseNextFrame;
	BOOL         m_bNoCoveredPauseNextFrame;
	BOOL         m_bEventNextFrame;
	BOOL         m_bNoEventNextFrame;
	BOOL         m_bFreezeCamNextFrame;
	BOOL         m_bNoFreezeCamNextFrame;
	BOOL         m_bUncoveredPauseNextFrame;
	BOOL         m_bNoUncoveredPauseNextFrame;

	BOOL         m_bDrawChildren;
	BOOL         m_bSkipDraw;
	BOOL         m_bDrawDemoShadows;
	SGraphicsPerformanceCounters m_PerfCounters;

	eDRAWMODE m_DrawMode;

	CActBase  *   m_lpActTbl[ACTID_CNT];
	DWORD         m_Globals[GLOBAL_CNT]; // also pointers

	CDrawBase *   m_lpCamRoot;
	CDrawBase * * m_lplpCamPtr;

	CActBase  *   m_lpDrawRoot;
	CActBase  * * m_lplpDrawPtr;

	CActBase  *   m_lpDrawSortRoot;
	CActBase  * * m_lplpDrawSortPtr;

	CActBase  *   m_lpDrawSortBinRoots[256];
	CActBase  * * m_lplpDrawSortBinPtrs[256];

	unsigned unused_0x87B4;

	LARGE_INTEGER m_ExecPerfCount;
	LARGE_INTEGER m_DrawPerfCount;

	unsigned     unused_0x87C8;
	unsigned     unused_0x87CC;
	DWORD        m_dwVblankCount;
	unsigned     unused_0x87D4;
	unsigned     unused_0x87D8;
	CActBase  *  m_lpActExecRoot;
	DWORD        m_dwFrameCount;
	DWORD        m_dwAnimFrame;
	DWORD        m_dwActCount;
	CDrawBase *  m_pCurrentDraw;
	eACTID       m_CurrentDrawActID;
	eACTID       m_CurrentDrawViewIndex;
	D3DMATRIX    m_mParentMatrix;
	unsigned     m_renderTargetKey0;
	unsigned     m_renderTargetKey1;

	CActMan(unsigned *, unsigned);
	virtual ~CActMan();
	void ActionExec();
	void drawOne(CActBase * lpAct, unsigned);
	void drawOnePass(
		eACTFLAG flagFilterAny1,
		int      drawArg1,
		int      drawArg2,
		eACTFLAG flagFilterAll,
		unsigned otherBitfieldFilterAny,
		eACTFLAG flagFilterNone,
		eACTFLAG flagFilterAny2
	);
	void drawLateTree(CActBase * lpAct);

	void setCoveredPauseNextFrame  (BOOL bVal);
	void setEventNextFrame         (BOOL bVal);
	void setFreezeCamNextFrame     (BOOL bVal);
	void setUncoveredPauseNextFrame(BOOL bVal);

	void DrawChildren();
	void DrawSkip();
	void Fatal();
	void SetDrawMode(eDRAWMODE Mode);

	void  SetGlobal(eGLOBAL Index, DWORD dwVal);
	DWORD GetGlobal(eGLOBAL Index);

	void InsertDrawList(CActBase * lpAct);
	void DeleteDrawList(CActBase * lpAct);

	void       RegisterAction(eACTID ActID , CActBase * lpAct);
	void       FreeActID           (eACTID ActID);
	CActBase * GetAction           (eACTID ActID);
	int        GetFreeActionID     (eACTID Min   , eACTID Max);
	BOOL       ActionIDAvail       (eACTID ActID);
	void       SwapActID           (eACTID ActID1, eACTID ActID2);

	void ClearScreen();
	void EnableDemoShadows();
	void SetLogosStarted(BOOL bVal);

	void       initSortDrawList();
	CActBase * getSortList();
	void       InsertDrawSortList(CActBase * lpAct);
	void       SortListByByte(DWORD dwSortKeyBitOffset);

	void SetFallbackBgColor(D3DCOLOR Color, BOOL bUseFallback);
	void Init();
	void drawAllPasses(eACTFLAG flagFilterAll, BOOL);
	void sortDrawList();
	void drawCameras();
	void draw();
	void RunFrame();
	int  RunMainLoop();
};
extern CActMan * g_lpActMan;

struct CActRoot : CActBase {
	CActRoot(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CActRoot();
};


#endif
