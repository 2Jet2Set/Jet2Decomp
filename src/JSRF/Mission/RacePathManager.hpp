/* JSRF Decompilation: JSRF/Mission/RacePathManager.hpp
Types of the object at 0x00066BB0:
CSysRacePathManager (race paths and the members that run them),
the controller rumble player CRumble, CSaveMenu, GraphicsSettings, the
skinned-model CModel CShadowModel, StageBin, CStageRegions (CStageRegions.hpp)
and CTalkRegistry.

Pointers inside the
stage files are offsets until StageBin::StageBin relocates them, so those
fields are OffPtr (CResourceManager.hpp).
*/

#ifndef RACEPATHMANAGER_HPP
#define RACEPATHMANAGER_HPP

#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include "../Effect/CLensFlare.hpp" // CModel
#include <xtl.h>
#include "../Files/CResourceManager.hpp"
#include "../Files/FileSection.hpp"
#include "../Stage/CSysBoxRegionManager.hpp"
#include "../Event/CSysCameraRegionManager.hpp"
#include "../Stage/CSysChallengeRegionManager.hpp"
#include "../Stage/CSysRouteSectionManager.hpp"
#include "../Stage/ExitNameRegionManager.hpp"
#include "../Effect/LightStack.hpp"
#include "../../MUSASHI/CDrawFactory.hpp"
#include "../../MUSASHI/CMGameGL.hpp"

// Race paths //////////////////////////////////////////////////////////////////

#include "../../MUSASHI/CollisionPlane.hpp"

// One section of a race path (0x6C bytes): two planes and a position
struct RaceSection {
	TrianglePlane a;        // 0x00
	TrianglePlane b;        // 0x30
	D3DVECTOR     position; // 0x60
};

// A section as read from the mission data (0x40 bytes)
struct RaceSectionSource {
	D3DVECTOR p0;
	D3DVECTOR p1;
	D3DVECTOR p2;
	D3DVECTOR p3;
	D3DVECTOR position; // 0x30
	DWORD     unused_0x3C;
};
struct RacePathSource {
	RaceSectionSource * sections;
	UINT                    count;
};

// 0x14 bytes
struct RacePath {
	RaceSection *               sections;        // 0x00
	UINT                            sectionCount;    // 0x04, number of sections
	int                             lapCounting;        // nonzero: lap counting path
	RacePath ** prevNext;        // 0x0C
	RacePath *  next;            // 0x10
};

// 0x58 bytes
struct CSysRacePathManagerMember {
	SegmentRecord                 line;      // 0x00
	BOOL                         crossed;   // 0x30, a section was crossed this frame
	D3DVECTOR                    normal;    // 0x34, normal of the crossed plane
	int                          countLaps;  // nonzero: count laps
	int                          section;   // 0x44, current section
	float                        distance;  // 0x48, to the current section
	int                          lap;       // 0x4C
	CSysRacePathManagerMember ** prevNext;  // 0x50
	CSysRacePathManagerMember *  next;      // 0x54
};

struct CSysRacePathManager {
	RacePath *   paths;       // 0x04
	RacePath **  pathsTail;   // 0x08
	CSysRacePathManagerMember *      members;     // 0x0C
	CSysRacePathManagerMember **     membersTail; // 0x10

	CSysRacePathManager() : paths(NULL), pathsTail(&paths), members(NULL), membersTail(&members) { }
	virtual ~CSysRacePathManager();

	RacePath * AddRacePath(RacePathSource * source, int lapCounting);
	void freeRacePath(RacePath * racePath);
	CSysRacePathManagerMember * addMember(int countLaps);
	void RemoveMember(CSysRacePathManagerMember * member);
	void UpdateMembers();
	int  getLapLength();
	void SetMemberSegment(CSysRacePathManagerMember * member, D3DVECTOR * previous, D3DVECTOR * position);
};
extern CSysRacePathManager g_RacePathManager;

// Controller rumble ///////////////////////////////////////////////////////////

// A rumble key: motor speed at a frame
struct RumbleKey {
	USHORT time;
	USHORT value;
};
struct RumblePattern {
	UINT            length; // frames
	RumbleKey * left;
	RumbleKey * right;
};
// Built-in patterns, indexed by the pattern number Start takes
extern RumblePattern * g_rumblePatterns[];

// The controller device
#include "../../MUSASHI/InputInterfaces.hpp"

extern UINT g_activeController;

// The rumble player, one pattern per controller
struct CRumble {
	RumblePattern * pattern[4]; // 0x00
	float               time[4];    // 0x10, frames since the start
	UINT                last[4];    // 0x20, last motor speeds sent

	void Start(UINT controller, int pattern, RumblePattern * custom);
	UINT GetSpeeds(int controller);
	void Advance(int controllerIndex);
	void Update(int controllerIndex, DWORD deviceIndex, IInputDevice * device);
};
extern CRumble g_rumble;

// Save menu ///////////////////////////////////////////////////////////////////

// One of the three menus of CSaveMenu (0x10 bytes; CSaveMenu::menus)
struct SaveMenuList {
	DWORD id;       // 0, 1, 2
	int   count;    // 0x04, number of items
	int   cursor;   // 0x08
	int   parentMenu;       // 0x0C, the menu this one returns to, -1 for the first
};
// An item of a menu (0x20 bytes)
struct SaveMenuItem {
	int   index;    // 0x00
	int   next;     // 0x04, menu to go to
	BOOL  enabled;  // 0x08
	DWORD slotUsed;       // 0x0C, set for the items of menu 1
	int   link[4];  // 0x10, neighbouring items of menu 0 (cursor moves)
};
#include "../Hud/RepeatTimer.hpp"
// Items of menu 0 (nine), copied by the constructor
extern SaveMenuItem g_saveMenuItemTemplate[9];
// Header index of each item of menu 0
extern int g_saveMenuHeaderIndices[];

// Start of the save file buffer; three encoded saves follow at 0x4C
struct SaveFile {
	BYTE         magic[4];  // "JSRF"
	DWORD        pad_0x04[6];
	SaveSlot slots[3];  // 0x1C
};

// ioMessages[language]
enum eIOMESSAGE {
	eIOMESSAGE_LOADING,
	eIOMESSAGE_CANTLOAD,
	eIOMESSAGE_UNITREMOVED,
	eIOMESSAGE_NOSPACE,
	eIOMESSAGE_SAVINGTOUNIT,
	eIOMESSAGE_SAVING,
	eIOMESSAGE_SAVEFAILED,
	eIOMESSAGE_LOADED            = 8,
	eIOMESSAGE_SAVED,
	eIOMESSAGE_RECONNECTPORT,
	eIOMESSAGE_BADDISC,
	eIOMESSAGE_RECONNECT,
	eIOMESSAGE_RECONNECTANDSTART,
	eIOMESSAGE_NOGRAFFITI
};

// Messages by language (char **[5])
extern char ** ioMessages[5];

// CMessageBox::flags
enum eMESSAGEFLAG {
	eMESSAGEFLAG_NOBOX        = 1 << 19, // no sprites: the screen is dimmed behind the text
	eMESSAGEFLAG_ACTIVATESPAD = 1 << 20, // makes the pad that closes it the active one
	eMESSAGEFLAG_PADCLOSES    = 1 << 21, // once it is connected
	eMESSAGEFLAG_STOPSGAME    = 1 << 22, // once the message is drawn
	eMESSAGEFLAG_SHOWSB       = 1 << 23,
	eMESSAGEFLAG_SHOWSA       = 1 << 24,
	eMESSAGEFLAG_CENTRED      = 1 << 25,
	eMESSAGEFLAG_ACLOSES      = 1 << 27,
	eMESSAGEFLAG_STARTCLOSES  = 1 << 29,
	eMESSAGEFLAG_DASHBOARD    = 1 << 31  // B and BACK go there
};

void ShowMessage(char * msg, int timeout, DWORD flags, int controllerThatCanDismiss);
int  IsFadeOver();
BOOL IsMessageBoxAbsent();
extern char g_saveFileName[]; // "JSRFDATA.SAV"
void showReconnectNMessage(UINT controllerId);
void showReconnectControllerMessage();

// Child actions of the save menu, created by ShowMenu
#include "../Menu/CSaveMediaMenu.hpp"
#include "../Menu/CSaveSlots.hpp"
#include "../Menu/CSaveConfirmMenu.hpp"

#include "../Menu/CSaveMenu.hpp"

// Graphics settings ///////////////////////////////////////////////////////////

struct SGraphicsSetting {
	unsigned    countedIfZero;
	char      * name;
	float       limits[3];
	float       value;
	unsigned    index;
};
enum eGRAPHICSSETTINGTYPE {
	eGRAPHICSSETTINGTYPE_WARP,
	eGRAPHICSSETTINGTYPE_WARP_X,
	eGRAPHICSSETTINGTYPE_WARP_Y,
	eGRAPHICSSETTINGTYPE_WARP_Z,
	eGRAPHICSSETTINGTYPE_GO,
	eGRAPHICSSETTINGTYPE_MEMORY,
	eGRAPHICSSETTINGTYPE_DRAW,
	eGRAPHICSSETTINGTYPE_COLOR,
	eGRAPHICSSETTINGTYPE_COLOR_R,
	eGRAPHICSSETTINGTYPE_COLOR_G,
	eGRAPHICSSETTINGTYPE_COLOR_B,
	eGRAPHICSSETTINGTYPE_AMBIENT,
	eGRAPHICSSETTINGTYPE_AMBIENT_R,
	eGRAPHICSSETTINGTYPE_AMBIENT_G,
	eGRAPHICSSETTINGTYPE_AMBIENT_B,
	eGRAPHICSSETTINGTYPE_SHADOWCOLOR,
	eGRAPHICSSETTINGTYPE_SHADOWCOLOR_A, // 0x10
	eGRAPHICSSETTINGTYPE_SHADOWCOLOR_R,
	eGRAPHICSSETTINGTYPE_SHADOWCOLOR_G,
	eGRAPHICSSETTINGTYPE_SHADOWCOLOR_B,
	eGRAPHICSSETTINGTYPE_BGCOLOR,
	eGRAPHICSSETTINGTYPE_BGCOLOR_R,
	eGRAPHICSSETTINGTYPE_BGCOLOR_G,
	eGRAPHICSSETTINGTYPE_BGCOLOR_B,
	eGRAPHICSSETTINGTYPE_MIPMAPLOD,
	eGRAPHICSSETTINGTYPE_MIPMAPLOD_BIAS,
	eGRAPHICSSETTINGTYPE_G_CONTRAST,
	eGRAPHICSSETTINGTYPE_G_CONTRAST_R,
	eGRAPHICSSETTINGTYPE_G_CONTRAST_G,
	eGRAPHICSSETTINGTYPE_G_CONTRAST_B,
	eGRAPHICSSETTINGTYPE_G_LUMINANCE,
	eGRAPHICSSETTINGTYPE_G_LUMINANCE_R,
	eGRAPHICSSETTINGTYPE_G_LUMINANCE_G, // 0x20
	eGRAPHICSSETTINGTYPE_G_LUMINANCE_B,
	eGRAPHICSSETTINGTYPE_GRIND,
	eGRAPHICSSETTINGTYPE_GRIND_NS,
	eGRAPHICSSETTINGTYPE_GRIND_XS,
	eGRAPHICSSETTINGTYPE_GRIND_NR,
	eGRAPHICSSETTINGTYPE_GRIND_XR,
	eGRAPHICSSETTINGTYPE_GIZA_NO,
	eGRAPHICSSETTINGTYPE_GIZA_NO_T,
	eGRAPHICSSETTINGTYPE_GIZA_SPEED,
	eGRAPHICSSETTINGTYPE_GIZA_SPEED_R,
	eGRAPHICSSETTINGTYPE_GIZA_SPEED_T,
	eGRAPHICSSETTINGTYPE_GIZA_SPEED_S,
	eGRAPHICSSETTINGTYPE_GIZA_GRIND,
	eGRAPHICSSETTINGTYPE_GIZA_GRIND_R,
	eGRAPHICSSETTINGTYPE_GIZA_GRIND_T,
	eGRAPHICSSETTINGTYPE_GIZA_GRIND_S, // 0x30
	eGRAPHICSSETTINGTYPE_GIZA_NORMAL,
	eGRAPHICSSETTINGTYPE_GIZA_NORMAL_R,
	eGRAPHICSSETTINGTYPE_GIZA_NORMAL_T,
	eGRAPHICSSETTINGTYPE_GIZA_NORMAL_S,
	eGRAPHICSSETTINGTYPE_GIZA_SDASH,
	eGRAPHICSSETTINGTYPE_GIZA_SDASH_R,
	eGRAPHICSSETTINGTYPE_GIZA_SDASH_T,
	eGRAPHICSSETTINGTYPE_GIZA_SDASH_S,
	eGRAPHICSSETTINGTYPE_GIZA_CAMZ,
	eGRAPHICSSETTINGTYPE_GIZA_CAMZ_ND,
	eGRAPHICSSETTINGTYPE_GIZA_CAMZ_XD,
	eGRAPHICSSETTINGTYPE_GIZA_CAMZ_NR,
	eGRAPHICSSETTINGTYPE_GIZA_CAMZ_XR,
	eGRAPHICSSETTINGTYPE_GIZA_CAMTRT,
	eGRAPHICSSETTINGTYPE_GIZA_CAMTRT_ND,
	eGRAPHICSSETTINGTYPE_GIZA_CAMTRT_XD, // 0x40
	eGRAPHICSSETTINGTYPE_GIZA_CAMTRT_NR,
	eGRAPHICSSETTINGTYPE_GIZA_CAMTRT_XR,
	eGRAPHICSSETTINGTYPE_GIZA_CAMANG_NA,
	eGRAPHICSSETTINGTYPE_GIZA_CAMANG_XA,
	eGRAPHICSSETTINGTYPE_GIZA_CAMANG_NR,
	eGRAPHICSSETTINGTYPE_GIZA_CAMANG_XR,
	eGRAPHICSSETTINGTYPE_GIZA_MESH,
	eGRAPHICSSETTINGTYPE_GIZA_MESH_IP,
	eGRAPHICSSETTINGTYPE_GIZA_MESH_AP,
	eGRAPHICSSETTINGTYPE_GIZA_MESH_BA,
	eGRAPHICSSETTINGTYPE_GIZA_CAMALPHA,
	eGRAPHICSSETTINGTYPE_GIZA_CAMALPHA_ENABLE,
	eGRAPHICSSETTINGTYPE_DIST,
	eGRAPHICSSETTINGTYPE_FOG,
	eGRAPHICSSETTINGTYPE_FOG_ENABLE,
	eGRAPHICSSETTINGTYPE_FOG_R, // 0x50
	eGRAPHICSSETTINGTYPE_FOG_G,
	eGRAPHICSSETTINGTYPE_FOG_B,
	eGRAPHICSSETTINGTYPE_FOG_RANGE,
	eGRAPHICSSETTINGTYPE_FOG_RANGE_NEAR,
	eGRAPHICSSETTINGTYPE_FOG_RANGE_FAR,
	eGRAPHICSSETTINGTYPE_POWER,
	eGRAPHICSSETTINGTYPE_WIRE_FRAME,
	eGRAPHICSSETTINGTYPE_WIRE_FRAME_ENABLE,
	eGRAPHICSSETTINGTYPE_TEXTURE,
	eGRAPHICSSETTINGTYPE_TEXTURE_NO,
	eGRAPHICSSETTINGTYPE_SCREENGAUGE,
	eGRAPHICSSETTINGTYPE_SCREENGAUGE_ENABLE,
	eGRAPHICSSETTINGTYPE_OWARI,
	eGRAPHICSSETTINGTYPE_COUNT
};

// The graphics settings
struct GraphicsSettings {
	float *             settings;               // 0x00, one per eGRAPHICSSETTINGTYPE
	UINT                settingsArrSizeInBytes; // 0x04
	DWORD               unused_0x08;
	DWORD               unused_0x0C;
	UINT                srcArrZeroCnt;          // 0x10
	SGraphicsSetting ** srcItemsMarked0;        // 0x14
	UINT *              offsetsFromPrevSrcItemMarked0; // 0x18

	GraphicsSettings();
	~GraphicsSettings() {
		VirtualFree(this->settings, 0, 0x8000);
	}
	float getGraphicsSetting(eGRAPHICSSETTINGTYPE setting);
};
extern GraphicsSettings g_graphicsSettings;
extern SGraphicsSetting g_graphicsSettingsSource[19][5];

// Skinned models //////////////////////////////////////////////////////////////

// Vertex of the models as read (0x18 bytes) and as built (0x24 bytes, with
// the index of the node's matrix)
struct ShadowSourceVertex {
	D3DVECTOR position;
	D3DVECTOR normal;
};
struct ShadowVertex {
	D3DVECTOR position; // 0x00
	DWORD     matrix;   // 0x0C
	D3DVECTOR normal;   // 0x10
	DWORD     pad_0x1C[2];
};

// The list objects of MUSASHI: a CShadowModel without flag 2 draws through one (from slot 0x20 of the source)
#include "../../MUSASHI/CShadowVolumeList.hpp"

// A CModel that draws a skinned model (vtable 0x001CC12C, 0x84 bytes)
struct CShadowModel : CModel {
	float shadowLength;
	DWORD unused_0x78;
	float shadowOffset;
	BOOL  drawPassNext;   // which pass DrawAt draws next

	CShadowModel();
	virtual ~CShadowModel();
	virtual void Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes);
	virtual void DrawAt(CModel * other);
	virtual int  Free();
	virtual void FreeMesh(ModelMesh * mesh);

	void CreateSingleBuffer(CMGameGL * gl, ModelNode * nodes, ModelMesh * mesh);
	void DrawShadowVolumes(CMGameGL * gl, CModel * other);
	void RedrawShadowVolumes(CMGameGL * gl, CModel * other);
	void DrawSingleBuffer(CMGameGL * gl, ModelMatrix * matrices);
};

// Shader tables of CMusashi::CreateShaders (declarations and functions)
extern DWORD g_modelLayouts[4];
extern DWORD g_gizaLayouts[2];
extern DWORD g_layeredLayouts[4];
extern DWORD g_paintLayouts[4];
extern void * g_plainPrograms[9];
extern void * g_gizaPrograms[2][9];
extern void * g_shadowPrograms[4];
extern void * g_scaledPrograms[4];
extern void * g_modelOutlinePrograms[4];
extern void * g_paintPrograms[4][9];
extern void * g_layeredPrograms[4][9];
extern void * g_modelPrograms[4][9];
extern DWORD g_batchProgram[];
extern DWORD g_shockRingProgram[];
extern BYTE g_pixelProgram0[];
extern BYTE g_pixelProgram1[];
extern BYTE g_pixelProgram2[];
extern BYTE g_pixelProgram3[];
extern BYTE g_pixelProgram4[];
extern BYTE g_pixelProgram5[];
extern BYTE g_pixelProgram6[];
extern BYTE g_pixelProgram7[];
extern BYTE g_pixelProgram8[];
extern BYTE g_pixelProgram9[];
extern BYTE g_pixelProgram10[];
// Vertex shader constant of DrawSingleBuffer
extern float g_skinShaderConstants[4];

// Stage data //////////////////////////////////////////////////////////////////

// Pointers in the stage files are stored as offsets and relocated in place
// by StageBin::StageBin.

struct Collisions;     // CSysColiManager.hpp
struct GrindPathGroup;

// An object of the stage (0x50 bytes)
struct StageObject {
	float matrix[16];
	int   model;      // 0x40, index into StageBin::models
	int   type;       // 0x44: 0 drawn as is, 1 sorted, 2 with its matrix, 3 transparent
	DWORD unused_0x48;
	float stage1VOffset;      // given to the model as CModel::+0x5C
};
struct StageObjectGroup {
	StageObject * objects;
	UINT          count;
};
// Zones of a visual region: values near a point, blended out to a radius
struct ColourZone {   // 0x40 bytes
	D3DVECTOR position;
	float     inner;      // 0x0C
	float     outer;      // 0x10
	float     inside[4];  // 0x14
	float     outside[4]; // 0x24
	DWORD     pad_0x34[3];
};
struct DirectionZone { // 0x30 bytes
	D3DVECTOR position;
	float     inner;       // 0x0C
	float     outer;       // 0x10
	D3DVECTOR inside;      // 0x14
	D3DVECTOR outside;     // 0x20
	DWORD     unused_0x2C;
};
struct LightZone {     // 0x80 bytes
	D3DVECTOR position;
	float     inner;       // 0x0C
	float     outer;       // 0x10
	D3DVECTOR direction;   // 0x14, inside
	D3DVECTOR direction2;  // 0x20, outside
	float     value;       // 0x2C, inside
	float     value2;      // 0x30, outside
	float     colour[4];   // 0x34
	float     colour2[4];  // 0x44
	float     ambient[4];  // 0x54
	float     ambient2[4]; // 0x64
	float     scale;       // 0x74, 1 / (outer - inner)
	DWORD     pad_0x78[2];
};
// A sub-region of a visual region (0x90 bytes), tested like the region
struct StageSubRegion {
	D3DVECTOR bounds[12];
};
// A visual region of the stage (0x154 bytes)
struct StageVisual {
	D3DVECTOR bounds[12];     // 0x00, tested with IsInVolume
	StageSubRegion * subs;    // 0x90
	UINT      subCount;       // 0x94
	UINT *    visible;        // 0x98, the regions visible from here
	UINT      visibleCount;   // 0x9C
	D3DVECTOR direction;      // 0xA0
	D3DCOLOR  colour;         // 0xAC
	DWORD     shadowSpecular1;
	D3DCOLOR  colour2;        // 0xB4
	DWORD     shadowSpecular2;
	D3DVECTOR direction2;     // 0xBC
	D3DCOLOR  lightColour;    // 0xC8
	D3DCOLOR  ambient;        // 0xCC
	float     value;          // 0xD0
	BOOL      fogEnable;      // 0xD4
	DWORD     fog[3];         // 0xD8
	float     fogDensity;     // 0xE4
	DWORD     key100Index;
	DWORD     key101Index;
	DirectionZone * directionZones; // 0xF0
	UINT      directionZoneCount;
	ColourZone * colourZones; // 0xF8
	UINT      colourZoneCount;
	ColourZone * colourZones2; // 0x100
	UINT      colourZoneCount2;
	LightZone * lightZones;   // 0x108
	UINT      lightZoneCount;
	DWORD     animGroup;
	BYTE      pad_0x114[0x40];
};
struct StageVisuals {
	StageObjectGroup * groups;  // [count]
	StageVisual *      regions; // [count]
	UINT               count;
};

// Header of the stage file
struct StageBinFile {
	DWORD collisions; // 0x00, offsets from the header
	DWORD unused_0x04;
	DWORD rails;      // 0x08
	DWORD railOffsetLimit;   // rail items below this are offsets
	DWORD visuals;    // 0x10
	DWORD unused_0x14;
	UINT  modelCount; // 0x18
	UINT  modelSetStarts[33]; // 0x1C: first model set of each group; [2] is also the model set count
};

// A model of the stage (0x14 bytes)
struct StageModel {
	DWORD      kind;
	UINT *     partTextures; // 0x04
	BOOL       lighting; // 0x08
	CModel * model;      // 0x0C
	int        refs;     // 0x10
};
// A model in the file of a model set: this, its textures and the model as a section. A kind of 0 ends the records;
// the set's own textures follow it (CTextureSlots::ParseTextureList).
struct StageModelRecord {
	UINT kind;          // 0x00
	UINT model;         // 0x04, index into StageBin::models
	UINT modelSize;     // 0x08, bytes of the section
	UINT mode;          // 0x0C
	UINT textureCount;  // 0x10
	UINT textures[1];   // 0x14
};
struct StageModelList {
	UINT count;
	UINT models[1];
};
struct StageModelSet {
	StageModelList * list;
	DWORD                handle;
};
// A sorted object (StageBin::draws, 0x10 bytes)
struct StageDraw {
	StageObject * object;
	float             depth;
	DWORD             key;    // 0x08, radix sort key
	StageDraw *   next;   // 0x0C
};

BOOL IsInVolume(D3DVECTOR * ref, D3DVECTOR * volume);
float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
float __cdecl fmin(float x, float y);
float __cdecl fmax(float x, float y);
int rint(float x);
extern BOOL g_lighting;
extern BOOL g_alphaBlendEnabled;
extern BOOL g_fogEnable;
extern DWORD g_specularEnable;
extern int g_texIndexPerStage[4];
// The step of each motion of the backdrop (StageBin::AdvanceBackdropMotions)
extern float g_backdropMotionIncrements[5];
// Light settings used outside every region
extern LightSettings g_defaultLightSettings;

// StageBin (vtable 0x001CC154, 0xC4C bytes)
struct StageBin {
	UINT                  modelCnt;     // 0x04
	Collisions *      collisions;   // 0x08
	GrindPathGroup ** fileRails;    // 0x0C, to 0x400 groups
	StageVisuals *    fileVisuals;  // 0x10
	StageModel *      models;       // 0x14
	StageModelSet *   modelSets;    // 0x18
	StageDraw *       draws;        // 0x1C
	UINT                  drawCount;    // 0x20
	StageDraw *       drawList;     // 0x24
	StageDraw * *     drawTail;     // 0x28
	StageDraw *       buckets[256]; // 0x2C
	StageDraw * *     bucketTails[256]; // 0x42C
	CModel *            backdropModels[10][5]; // 0x82C
	UINT *                backdropPartTextures[10][5];   // 0x8F4
	struct Motion *       backdropMotions[10][5];
	float                 backdropFrames[10][5];
	void *                stageTBinBuf;      // 0xB4C
	DWORD                 extraTextures[40];
	UINT                  extraTextureCount;
	DWORD                 key100Handles[10];
	DWORD                 key101Handles[10];
	int                   animGroup;
	StageBinFile *    fileBuf;           // 0xC48

	Collisions * GetCollisions();
	GrindPathGroup ** GetRails();

	StageBin(void * stgBinBuf);
	virtual ~StageBin();

	BOOL IsGroupLoaded(int group);
	void ReleaseGroup(int group);
	void KeepBackdropMotions(FileSection * file);
	void LoadExtraModels(FileSection * file);
	void SetAnimGroup(int group);
	StageVisuals * GetVisuals();
	void SetKeyHandles();
	void AdvanceBackdropMotions();
	void DrawSorted();
	void RadixPass(UINT shift);
	void LoadModelSet(UINT modelSet, UINT * filePos);
	void DrawStatic();
	void DrawTransparent();
	void DrawOwnMatrix();
	float ListSorted();
};

// CTalkRegistry (0x14 bytes, no vtable): talk characters and the trigger regions tested against them
struct TalkTrigger {
	D3DVECTOR         position;
	int               index;
	int               character;   // 0x10
	int               characterIndex;
	BOOL              canTalk;
	BOOL              entered;
	BOOL              noEvent;
	int               characterId;    // character id to match
	BOOL              talkPressed;
	BOOL              canStart;
	BOOL              talking;
	TalkTrigger * next;        // 0x34
};
// An entry of a talk character (0x48 bytes): an actor id and its placement
struct TalkEntry {
	int   id;        // character id, -1 for none
	DWORD talkAnimations;   // the low word + 6 and the high word + 1 go to the player state
	float matrix[16]; // 0x08
};
// A talk character of the mission data (0x170 bytes)
struct TalkCharacter {
	BOOL  boundsOnly;
	int   event;        // -1: no event
	BYTE  matrix[0x40];
	D3DVECTOR bounds[12];  // 0x48
	D3DVECTOR bounds2[12]; // 0xD8
	TalkEntry * entries;
	UINT   entryCount;
};
// A talk character in the list of CTalkRegistry (0x190 bytes)
struct TalkCharacterNode {
	TalkEntry *           entries;      // 0x00, copy of character.entries
	UINT                  entryCount;   // 0x04
	TalkCharacter         character;    // 0x08
	int                   id;           // 0x178
	int                   index;        // 0x17C
	UINT                  enteredTrigger;
	int                   event;        // 0x184
	TalkCharacterNode * * prevNext;     // 0x188
	TalkCharacterNode *   next;         // 0x18C
};
#include "CTalkRegistry.hpp"

#endif
