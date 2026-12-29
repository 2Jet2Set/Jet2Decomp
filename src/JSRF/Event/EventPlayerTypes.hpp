/* JSRF Decompilation: JSRF/Event/EventPlayerTypes.hpp
Declarations for the CEventPlayer object (vtable 0x001C4BA8, id 0x1DDD,
0x0001DEF0-0x000239C9; it ends before ~CEventCamera of CEventCamera): the
teleporter manager's member list, CCopSpawnView, the event's actors and the
event itself (EventPlayerTypes.cpp, one translation unit).

CEventPlayer plays an event: its data record (the event file, FileGet type 9)
holds the actors (entities) with their keyframes; the loader allocates what
each actor needs and the update steps them.
*/

#ifndef EVENTPLAYERTYPES_HPP
#define EVENTPLAYERTYPES_HPP

#include <string.h>
#include "Action.hpp"
#include "../Files/SaveData.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>
#include "../Files/Files.hpp"
#include "../Stage/PlaneRegionManager.hpp"
#include "../../MUSASHI/MMath.hpp"
#include "../Menu/ScreenBars.hpp"
#include "../Player/Motion.hpp"
#include "../Mission/CModel.hpp"

#include "EventData.hpp"

// Three look values of an actor (copied as a block)
struct EventLook {
	int value[3];
};

// An actor of the event (0xA8 bytes)
struct EventEntity {
	DWORD                   unused_0x00;
	DWORD                   unused_0x04;   // -1 when made
	EventEntityRecord * record;      // 0x08
	struct CPlayerStandIn *   player;   // the player of the actor (its look)
	D3DVECTOR               direction;   // 0x10
	D3DVECTOR               position;    // 0x1C
	D3DVECTOR               prevPosition; // 0x28, the position of the last frame
	DWORD                   pathValue;    // value of the path point (SampleActor)
	int                     pathId;    // index in EventData::pathTilts
	int                     turn;
	int                     roll;
	int                     pitch;
	int                     heading;
	int *                   effectHandles;    // allocated by the loader
	int *                   soundHandles;    // allocated by the loader
	int                     motion;      // index of the motion, -1 none
	int                     secondMotion;      // index of the second motion, -1 none
	float                   motionFrame;
	float                   secondMotionFrame;      // frame of the second motion
	float                   effectFrame;    // a random value up to 15, set when made
	UINT                    mover;       // 0x68, index in g_loadMovers and g_updateMovers
	float                   blend;       // 0x6C, weight of the second of two motions that play together
	Motion *                blendedPose;    // made by NewAnimation from the first motion
	struct CClothGrid * firstGrid;         // made by MakeClothGrids
	struct CClothGrid * secondGrid;
	int                     blinkFrames;    // a countdown
	int                     drawPhase;    // 8 when made
	int                     modelState;    // -1 when made
	int                     stateFrames;    // a countdown of StepModelState
	DWORD                   characterId;    // file id of the actor (-1 none)
	EventLook           look;        // 0x90, the look values of the player (eyes, mouth, head)
	int                     voiceHold;          // -1 when made
	int                     voiceLine;    // -1 when made
	float                   speed;    // distance of the actor to its last position (StepPlayerActor)

	// 0x0001E4D0, made with operator new(0xA8) for each record of the event
	EventEntity(EventEntityRecord * record);
};

// g_partSources, by EventData::partSource: where the parts of the kind come from (0x10 bytes)
struct EventPartSource {
	eFILETYPE type;
	int       count;     // how many parts
	UINT      id;
	int       shadowPart; // the shadow model (-1 none), which has no outline
};
extern EventPartSource g_partSources[];

// Plays an event: its actors, camera, texts and sounds (id 0x1DDD, vtable 0x001C4BA8, 0x108 bytes)
struct CEventPlayer : CActBase {
	DWORD            unused_0x44;
	float            matrix[16];   // 0x48, stored by the draw
	int              state;        // 0x88, 0 loading, 1 waiting for the sound, 2 playing
	UINT             eventId;      // 0x8C
	UINT             index;        // 0x90, row of eventId in g_eventMappings
	int              frame;        // 0x94, the frame of the event
	int              frameHold;
	BYTE             pad_0x9C[0xB0 - 0x9C];
	int              textBox;      // 0xB0, window of the subtitle box (g_subtitleBoxes, 5 for the second box)
	int              page;         // 0xB4, page of the line showing
	BOOL             voiceSlot;             // the voice stream that starts next (PlayVoiceStreams)
	
	float *          depths;       // 0xBC, depth of each visible actor
	int *            order;        // 0xC0, the actors by depth
	int              visibleCount; // 0xC4
	int              regionHandle;     // handle of the camera region (CStageRegions::FindRegion)
	float            lastStageFrames[4]; // 0xCC, frames of the four animations of enemy file 0x14 (StepClothGrids)
	EventData *  data;         // 0xDC
	EventEntity ** entities;   // 0xE0
	D3DVECTOR        sceneTarget;    // 0xE4, set by SampleScene from the scene animation
	DWORD            sceneRoll;
	DWORD            sceneFov;
	DWORD            sceneFlags;     // flags of the scene segment
	int              pageCountdown; // 0xFC, frames left on the page showing
	int              lineWait;     // 0x100, frames to wait before the next line
	int              line;         // 0x104, index of the line showing (-1 before the first)

	CEventPlayer(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int eventId);   // 0x0001E540
	virtual ~CEventPlayer();                                                          // 0x00022990, scalar deleting destructor 0x00023380

	void PatchActors();
	float MapThroughCurve(int curve, float t);
	int   FindSegment(int entity, UINT frame, int useScene, UINT * kind);
	int   FindMotions(int entity, UINT frame, int * out);
	int   MotionFrames(int entity, int frame, int * indices, float * frames);
	void  SampleScene(int entity, int index, int frame, D3DVECTOR * out);
	void  SamplePath(int entity, int segment, int frame, D3DVECTOR * position, D3DVECTOR * direction, DWORD * value);
	int   SampleActor(int entity, UINT frame, D3DVECTOR * position, int * pathId, D3DVECTOR * direction, DWORD * value, int useScene);
	int   ActorHeading(int entity);
	void EndEvent();                             // 0x0001E8C0
	void LoadMotion(UINT index);
	void LoadActorParts(UINT kind);
	void UseFixedTextureKey(UINT entity);
	void MakeClothGrids(UINT entity);
	void UpdateBlink(UINT entity);
	void AdvanceRoboGlow(UINT entity);
	void AdvanceBarricadeEffect(UINT entity);
	void AdvanceSearchLightGlow(UINT entity);
	void StepClothGrids(UINT entity);
	void AdvancePatcarLight(UINT entity);
	void DrawShadow();
	void DrawPlayerParts(int entity, int phase, Motion * animation, float unused);
	void DrawWithShadow(int entity, int phase, Motion * animation, float unused);
	void DrawNoiseTank(int entity, int phase, Motion * animation, float unused);
	void DrawArmKaijin(int entity, int phase, Motion * animation, float frame);
	void DrawFireKaijin(int entity, int phase, Motion * animation, float frame);
	void DrawHayashi(int entity, int phase, Motion * animation, float frame);
	void DrawTank(int entity, int phase, Motion * animation, float frame);
	void DrawSecondPart(int entity, int phase, Motion * animation, float frame);
	void DrawRobo(int entity, int phase, Motion * animation, float frame);
	void DrawRoboWreck(int entity, int phase, Motion * animation, float frame);
	void DrawFirstPart(int entity, int phase, Motion * animation, float frame);
	void DrawTrainWreck(int entity, int phase, Motion * animation, float frame);
	void DrawTaggedAkumu(int entity, int phase, Motion * animation, float frame);
	void DrawAkumu(int entity, int phase, Motion * animation, float frame);
	void DrawPatcar(int entity, int phase, Motion * animation, float frame);
	void DrawGosousha(int entity, int phase, Motion * animation, float frame);
	void DrawSearchLight(int entity, int phase, Motion * animation, float frame);
	void DrawWithShadowAtFrame(int entity, int phase, Motion * animation, float frame);
	void DrawZako(int entity, int phase, Motion * animation, float frame);
	void DrawAllParts(int entity, int phase, Motion * animation, float frame);
	void DrawActor(int entity, int phase);
	void DrawPlacedActor(int index, unsigned phase);
	void PlaceEventCamera();
	int  StepSubtitles();
	void RunSoundCues(UINT entity);
	void PlayVoiceStreams();
	void UpdateLooks(UINT entity);
	void StartScreenFades();
	void RunEffectCues(UINT entity);
	void StepModelState(UINT entityIndex);
	void StepPlayerActor(UINT entity);
	void SetDrawStates();
	void SortDepths(int mode, int first, int last);
	void StepActors();
	void LoadEventData(void * unused);

	void SortActors();                         // 0x000231E0
	void LoadEvent();                         // 0x000233A0

	virtual void Exec0Event();                   // 0x00023790
	virtual void DrawListEvent(unsigned phase);  // 0x000232A0
	void Nop1Arg(UINT entity) { }   // what the mover tables hold for a mover with nothing to do
};

// Method pointers by actor mover: the loader calls g_loadMovers, the update g_updateMovers
extern void (CEventPlayer::*g_loadMovers[])(UINT entity);
extern void (CEventPlayer::*g_updateMovers[])(UINT entity);
extern void (CEventPlayer::*g_drawMovers[])(int entity, int phase, Motion * animation, float frame);

// The table of the events
#include "EventMapping.hpp"

// Calls on other objects and globals
void StopVoiceLines();
void ResumeVoiceStream(BOOL index);
void PrepareVoiceStream(BOOL slot, int id);
UINT GetVoiceLineState(int which);
void FadeStream(int slot, UINT mode, float target, UINT frames);
Motion * NewAnimation(Motion * anim, UINT frames);
int  GetWindowState(int kind);
void __cdecl SetBarsTarget(int target);
void __cdecl SetBarsFrames(float frames);

// 0x1EBAD0 and 0x1EBAE0: the full screen, in .data
extern D3DRECT g_fullScreenViewport;
extern D3DRECT g_eventFullScreenRect;

#include "../../MUSASHI/CollisionPlane.hpp"
struct ModelMesh;
struct Motion;
BOOL PoseTreeBlend(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB, float blend);
void __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
float __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);
float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);

// A teleporter of g_TeleporterManager (0x8C bytes): two planes and the run
// behind them; the members that cross a plane take the run
struct Teleporter {
	TrianglePlane     a;            // 0x00
	TrianglePlane     b;            // 0x30
	D3DVECTOR         start;        // 0x60
	D3DVECTOR         end;          // 0x6C
	D3DVECTOR         cameraPosition; // 0x78
	Teleporter * * prevNext;    // 0x84
	Teleporter *  next;         // 0x88
};
#include "../Actor/TeleporterMember.hpp"
// The cloth of an actor
#include "../Core/CClothGrid.hpp"

#include "../Mission/CModel.hpp"

// The player of an actor
#include "../Player/CPlayerStandIn.hpp"

// Look indices of the player to the values its model takes (4 each), in .data
extern int g_lookParts[3][4];

BOOL StopSound(int handle);
// Style of a subtitle line to the text box it uses (.rdata)
extern const int g_subtitleBoxes[];
// The subtitle texts by language (0x2D each), in .data
extern char * g_talkSpeakerNames[6][45];
void TurnPage(int kind);
void ShowTextMessage(int kind, int iconCharacter, UINT charDelay, char * str, int canSkip);
int __cdecl MakeEventEffect(struct ParticleParams * settings, D3DVECTOR * position, D3DVECTOR * direction);
void __cdecl StopEffectEmission(int handle);
void __cdecl SetEffectPosition(int handle, D3DVECTOR * position);
void __cdecl SetEffectDirection(int handle, D3DVECTOR * direction);
BOOL SetSoundPosition3D(int handle, D3DVECTOR * position);

// Two points of the stage, read as three floats
extern float g_clothSphereOffset2[3];
extern float g_clothSphereOffset1[9];
extern float g_lastStagePosition[3];
#include "../Effect/LightStack.hpp"

// Mission data of a cop spawn (read by offset)
struct CopSpawnData {
	D3DVECTOR cameraPos1;   // 0x00
	DWORD     unused_0x0C;
	D3DVECTOR cameraPos2;   // 0x10
	DWORD     unused_0x1C;
	D3DVECTOR position;     // 0x20
	BYTE      unused_0x2C[0x40 - 0x2C];
};

// The camera view shown when cops spawn (id 0x1DDF, vtable 0x001C45C8, 0xD8
// bytes): the same camera as CGraffitiSoulSpawnView (GraffitiSoulViews), whose
// methods the linker folded with this class's.
struct CCopSpawnView : CDrawBase {
	D3DVECTOR position;     // 0x98, the camera target
	D3DVECTOR cameraPos1;   // 0xA4
	D3DVECTOR cameraPos2;   // 0xB0
	int       rollStart;    // 0xBC, 0x9BE, the roll the camera starts with
	int       rollEnd;      // 0xC0, -0xC83, the roll it ends with
	int       fieldOfView;  // 0xC4, 0x471C, the projection angle
	float     progress;     // 0xC8, 0..1 of the camera move
	float     progressStep; // 0xCC, per frame (1/90)
	unsigned  stage;        // 0xD0, 0 moving, 1 holding
	unsigned  framesLeft;   // 0xD4, in the stage (90, then 30)

	CCopSpawnView(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, CopSpawnData * mssnData);
	virtual ~CCopSpawnView();

	// Folded into 0x00042890 of GraffitiSoulViews (same body, other class)
	void PlaceCamera();

	virtual void Exec0FreezeCam();   // inline, folded into 0x00042880 (GraffitiSoulViews)
	virtual void Exec1FreezeCam();   // 0x0001E3C0
	virtual void DrawListFreezeCam(unsigned phase);   // 0x0001E1A0
};

int createCopSpawnView(CActBase * mssn, CopSpawnData * mssnData);   // 0x0001E460

int AngleDiff(int a, int b);   // GraffitiSoulViews.hpp
void __cdecl EndEffect(int handle);
void EndWindow(int kind);
float __cdecl FSqrt(float x);
int __cdecl ASin(float x);
float __cdecl Lerp(float x, float y, float z);
extern int g_texIndex;
void FreeAnimation(void * ptr);
void pauseMusicVoiceStreams(BOOL paused);
void PauseVoiceLine(int paused);
int TextureKeyForKind(int kind);   // FileManager.hpp

UINT findInEventMappingArray(UINT targetId);   // 0x0002ABC0

#endif
