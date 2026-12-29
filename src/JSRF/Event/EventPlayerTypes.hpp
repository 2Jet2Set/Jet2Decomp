/* JSRF Decompilation: JSRF/Event/EventPlayerTypes.hpp
CEventPlayer and the actors of an event. The event's file (EventData.hpp) holds a record for each actor with
its course in key frames. Also here: CCopSpawnView and the teleporters.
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

// How an actor looks: which eyes, mouth and arms or head it shows
struct EventLook {
	int value[3];
};

struct EventEntity {
	// pathValue: what a player's model does on the path
	enum {
		PATH_SKATE,
		PATH_JUMP,
		PATH_FALL,  // only while it moves
		PATH_GRIND
	};

	// modelState: a player's model that has no motion of its own
	enum {
		MODEL_LAND,          // plays to its end
		MODEL_STARTSKATE,
		MODEL_SKATE,
		MODEL_LEAVEGRIND,    // with a jump
		MODEL_STARTJUMP,
		MODEL_JUMP,
		MODEL_JUMPTOP,
		MODEL_JUMPFALL,
		MODEL_DROPFROMGRIND,
		MODEL_STARTFALL,
		MODEL_FALL,
		MODEL_LONGFALL,
		MODEL_ENTERGRIND,    // never set
		MODEL_STARTGRIND,
		MODEL_GRIND
	};

	DWORD                   unused_0x00;
	DWORD                   unused_0x04;
	EventEntityRecord * record;      // 0x08
	struct CPlayerStandIn *   player;   // for a player's model
	D3DVECTOR               direction;   // 0x10
	D3DVECTOR               position;    // 0x1C
	D3DVECTOR               prevPosition; // 0x28, in the last frame
	DWORD                   pathValue;    // of the path where it is, PATH_
	int                     pathId;
	int                     turn;
	int                     roll;
	int                     pitch;
	int                     heading;
	int *                   effectHandles;    // one for each entry of record->effects
	int *                   soundHandles;    // one for each entry of record->cues
	int                     motion;      // index in EventData::motions, -1 none
	int                     secondMotion;      // a second one that plays at the same time, -1 none
	float                   motionFrame;
	float                   secondMotionFrame;
	float                   effectFrame;    // of the light or glow that belongs to it, starts at random
	UINT                    mover;       // 0x68, eEVENTACTOR: row of g_loadMovers, g_updateMovers and g_drawMovers
	float                   blend;       // 0x6C, weight of the second motion
	Motion *                blendedPose;
	struct CClothGrid * firstGrid;         // its two pieces of cloth
	struct CClothGrid * secondGrid;
	int                     blinkFrames;    // left of a blink
	int                     drawPhase;    // eDRAWPHASE_SORTED2, or eDRAWPHASE_SORTED3 for lights
	int                     modelState;    // MODEL_ (StepModelState), -1 at first
	int                     stateFrames;    // left in the modelState
	DWORD                   characterId;    // -1 none
	EventLook           look;        // 0x90
	int                     voiceHold;          // always -1
	int                     voiceLine;    // index in the record's voices, -1 none
	float                   speed;    // 0, or 100 when it has moved in this frame

	EventEntity(EventEntityRecord * record);
};

// What an actor of an event is: the row of g_partSources, and of the tables of the movers
enum eEVENTACTOR {
	eEVENTACTOR_NONE,
	eEVENTACTOR_OWN,        // the event's own models
	eEVENTACTOR_PLAYER,
	eEVENTACTOR_HAYASHI,
	eEVENTACTOR_KEIKAN,
	eEVENTACTOR_ARMKAIJIN,
	eEVENTACTOR_FIREKAIJIN,
	eEVENTACTOR_ARMED,
	eEVENTACTOR_KIGURUMI,
	eEVENTACTOR_ZAKO,
	eEVENTACTOR_NOISETANK1,
	eEVENTACTOR_NOISETANK2,
	eEVENTACTOR_PEOPLE,
	eEVENTACTOR_TANK1,
	eEVENTACTOR_ROBO1,
	eEVENTACTOR_TRAIN1,
	eEVENTACTOR_TOWER,
	eEVENTACTOR_TANK2,
	eEVENTACTOR_ROBO2,      // with another first part
	eEVENTACTOR_TRAIN2,     // one part of it
	eEVENTACTOR_AKUMU1,
	eEVENTACTOR_TRAIN3,     // another part
	eEVENTACTOR_ZAKO2,
	eEVENTACTOR_PATCAR,
	eEVENTACTOR_AKUMU2,
	eEVENTACTOR_ESCORTCAR,  // only as a mover, by the name of the model, as the next
	eEVENTACTOR_SEARCHLIGHT
};

// Where the parts of a kind of actor come from (EventData::partSource)
struct EventPartSource {
	eFILETYPE type;
	int       count;     // number of parts
	UINT      id;
	int       shadowPart; // the one that is its shadow model, -1 none
};
extern EventPartSource g_partSources[];

// Plays an event (vtable 0x001C4BA8)
struct CEventPlayer : CActBase {
	// A segment of an actor's course (FindSegment)
	enum {
		SEGMENT_PATH,
		SEGMENT_FOLLOW, // another actor
		SEGMENT_SCENE
	};

	enum {
		STATE_WAITS_FOR_FILE,
		STATE_WAITS_FOR_VOICE,
		STATE_PLAYS
	};

	enum {
		SCENE_FOV      = 1 <<  0,
		SCENE_POSITION = 1 <<  1,
		SCENE_ROLL     = 1 <<  2,
		SCENE_TARGET   = 1 <<  3
	};

	DWORD            unused_0x44;
	float            matrix[16];   // 0x48, the view of the camera
	int              state;        // 0x88
	UINT             eventId;      // 0x8C
	UINT             index;        // 0x90, row of eventId in g_eventMappings
	int              frame;        // 0x94, of the event
	int              frameHold;
	BYTE             pad_0x9C[0xB0 - 0x9C];
	int              textBox;      // 0xB0, window that shows the subtitle
	int              page;         // 0xB4, page of the line
	int              voiceSlot;             // the stream of the next voice, 0 or 1
	
	float *          depths;       // 0xBC, distance of each actor from the camera
	int *            order;        // 0xC0, the actors in the order of depths
	int              visibleCount; // 0xC4
	int              regionHandle;     // the region that the camera is in
	float            lastStageFrames[4]; // 0xCC, for the four models of the last stage
	EventData *  data;         // 0xDC
	EventEntity ** entities;   // 0xE0
	D3DVECTOR        sceneTarget;    // 0xE4, what a scene gives for the camera
	DWORD            sceneRoll;
	DWORD            sceneFov;
	DWORD            sceneFlags;     // SCENE_..., what the scene gives
	int              pageCountdown; // 0xFC, frames left for the page
	int              lineWait;     // 0x100, frames until the next line
	int              line;         // 0x104, of the subtitles, -1 before the first

	CEventPlayer(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int eventId);
	virtual ~CEventPlayer();

	void PatchActors();
	float MapThroughCurve(int curve, float t);
	int   FindSegment(int entity, UINT frame, int useScene, UINT * kind);
	int   FindMotions(int entity, UINT frame, int * out);
	int   MotionFrames(int entity, int frame, int * indices, float * frames);
	void  SampleScene(int entity, int index, int frame, D3DVECTOR * out);
	void  SamplePath(int entity, int segment, int frame, D3DVECTOR * position, D3DVECTOR * direction, DWORD * value);
	int   SampleActor(int entity, UINT frame, D3DVECTOR * position, int * pathId, D3DVECTOR * direction, DWORD * value, int useScene);
	int   ActorHeading(int entity);
	void EndEvent();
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

	void SortActors();
	void LoadEvent();

	virtual void Exec0Event();
	virtual void DrawListEvent(unsigned phase);
	void Nop1Arg(UINT entity) { }
};

// What an actor needs when it is loaded, in each frame and to be drawn, by its mover
extern void (CEventPlayer::*g_loadMovers[])(UINT entity);
extern void (CEventPlayer::*g_updateMovers[])(UINT entity);
extern void (CEventPlayer::*g_drawMovers[])(int entity, int phase, Motion * animation, float frame);

#include "EventMapping.hpp"

void StopVoiceLines();
void ResumeVoiceStream(int slot);
void PrepareVoiceStream(int slot, int id);
UINT GetVoiceLineState(int which);
void FadeStream(int slot, UINT mode, float target, UINT frames);
Motion * NewAnimation(Motion * anim, UINT frames);
int  GetWindowState(int kind);
void __cdecl SetBarsTarget(int target);
void __cdecl SetBarsFrames(float frames);

extern D3DRECT g_fullScreenViewport;
extern D3DRECT g_eventFullScreenRect;

#include "../../MUSASHI/CollisionPlane.hpp"
struct ModelMesh;
struct Motion;
BOOL PoseTreeBlend(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB, float blend);
void __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
float __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);
float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);

// A teleporter: two planes, and the way that one who crosses a plane is moved along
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
#include "../Core/CClothGrid.hpp"

#include "../Mission/CModel.hpp"

#include "../Player/CPlayerStandIn.hpp"

// The parts of a player's file for the look values 0 to 3
extern int g_lookParts[3][4];

BOOL StopSound(int handle);
// The window of a subtitle by its style
extern const int g_subtitleBoxes[];
// The names of the speakers by language and character
extern char * g_talkSpeakerNames[6][45];
void TurnPage(int kind);
void ShowTextMessage(int kind, int iconCharacter, UINT charDelay, char * str, int canSkip);
int __cdecl MakeEventEffect(struct ParticleParams * settings, D3DVECTOR * position, D3DVECTOR * direction);
void __cdecl StopEffectEmission(int handle);
void __cdecl SetEffectPosition(int handle, D3DVECTOR * position);
void __cdecl SetEffectDirection(int handle, D3DVECTOR * direction);
BOOL SetSoundPosition3D(int handle, D3DVECTOR * position);

extern D3DVECTOR g_clothSphereOffset2;
extern D3DVECTOR g_clothSphereOffset1;
extern float g_lastStagePosition[3];
#include "../Effect/LightStack.hpp"

// Where the police arrive, as the mission has it
struct CopSpawnData {
	D3DVECTOR cameraPos1;   // 0x00
	DWORD     unused_0x0C;
	D3DVECTOR cameraPos2;   // 0x10
	DWORD     unused_0x1C;
	D3DVECTOR position;     // 0x20
	BYTE      unused_0x2C[0x40 - 0x2C];
};

// The view of the place where the police arrive (vtable 0x001C45C8): the camera flies from cameraPos1 to
// cameraPos2 and stays there for a moment.
struct CCopSpawnView : CDrawBase {
	enum {
		STAGE_FLIES,
		STAGE_STAYS
	};

	D3DVECTOR position;     // 0x98, what it looks at
	D3DVECTOR cameraPos1;   // 0xA4
	D3DVECTOR cameraPos2;   // 0xB0
	int       rollStart;    // 0xBC
	int       rollEnd;      // 0xC0
	int       fieldOfView;  // 0xC4
	float     progress;     // 0xC8, 0 to 1
	float     progressStep; // 0xCC, a frame
	unsigned  stage;        // 0xD0, 0 flies, 1 stays
	unsigned  framesLeft;   // 0xD4, of the stage

	CCopSpawnView(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, CopSpawnData * mssnData);
	virtual ~CCopSpawnView();

	void PlaceCamera();

	virtual void Exec0FreezeCam();
	virtual void Exec1FreezeCam();
	virtual void DrawListFreezeCam(unsigned phase);
};

int createCopSpawnView(CActBase * mssn, CopSpawnData * mssnData);

int AngleDiff(int a, int b);
void __cdecl EndEffect(int handle);
void EndWindow(int kind);
float __cdecl FSqrt(float x);
int __cdecl ASin(float x);
float __cdecl Lerp(float x, float y, float z);
extern int g_texIndex;
void FreeAnimation(void * ptr);
void pauseMusicVoiceStreams(BOOL paused);
void PauseVoiceLine(int paused);
int TextureKeyForKind(int kind);

UINT findInEventMappingArray(UINT targetId);

#endif
