/* JSRF Decompilation: JSRF/Event/EventData.hpp
The data of an event, which FileManager::readEvent builds from the files of the event
(EventFiles.cpp) and CEventPlayer plays. Every table is a count followed by its arrays,
one element per count in each. An unused_0xNN is stored from the file and read by nothing.
*/

#ifndef EVENTDATA_HPP
#define EVENTDATA_HPP

#include <xtl.h>
#include "../Files/Language.hpp"

struct CModel;
struct CShadowModel;
struct CClothGrid;
struct CameraAnim;
struct Motion;

// The sound cues of an actor (0x24 bytes)
struct EventCues {
	UINT      count;
	UINT *    start;       // 0x04, frame the sound starts on
	UINT *    stop;        // 0x08, frame it stops on (0: never)
	UINT *    sound;       // 0x0C
	UINT *    volume;      // 0x10, second argument of playSound
	UINT *    unused_0x14;
	D3DVECTOR * position;  // 0x18
	int *     model;       // 0x1C, the cue is also set on the model
	int *     part;        // 0x20
};

// The effect cues of an actor (0x24 bytes)
struct EventEffects {
	UINT      count;
	UINT *    start;       // 0x04, frame the effect starts on
	UINT *    stop;        // 0x08, frame it stops on
	UINT *    kind;        // 0x0C, index in EventData::effectFiles
	UINT *    model;       // 0x10, the effect is also set on the model
	UINT *    part;        // 0x14
	D3DVECTOR * position;  // 0x18
	D3DVECTOR * direction; // 0x1C
	UINT *    unused_0x20;
};

// The record an actor of the event is made from (0x12C bytes)
struct EventEntityRecord {
	UINT     unused_0x00;
	UINT     kind;            // 0x04, index in the flag arrays of the event data
	BOOL     hasPlayerModel;
	DWORD    unused_0x0C;
	DWORD    unused_0x10;
	UINT     pathCount;       // 0x14, the path segments
	int *    pathIds;         // 0x18, path (index in the event data's path tables) of each segment
	UINT *   pathStart;       // 0x1C, first frame of each segment
	UINT *   pathEnd;         // 0x20
	UINT     spanCount;       // 0x24
	UINT *   spanValueIndices;
	UINT *   spanStart;
	UINT *   spanEnd;
	UINT     motionCount;     // 0x34
	int *    motions;         // 0x38, indices in the event data's motions
	UINT *   motionStart;     // 0x3C, first frame of each motion
	UINT *   motionEnd;       // 0x40
	int *    motionLoop;      // 0x44, the motion loops
	UINT *   motionLength;    // 0x48, last frame of each motion
	int *    motionRandom;    // 0x4C, 1: the loader starts the motion on a random frame
	UINT *   unused_0x50;
	float *  motionSpeed;     // 0x54, animation frames per event frame, doubled
	UINT     sceneCount;      // 0x58, the scene segments (the actor follows a scene animation)
	UINT *   sceneAnimationIds;
	UINT *   sceneStart;      // 0x60, first frame of each segment
	UINT *   sceneEnd;        // 0x64
	int *    sceneFlags;      // 0x68, copied to CEventPlayer::sceneFlags (bit 1: use the animation position)
	UINT *   sceneFrame;      // 0x6C, frame of the animation at the start
	UINT *   sceneParent;     // 0x70, actor whose path gives the position (0: the fixed position)
	D3DVECTOR * scenePosition;  // 0x74
	D3DVECTOR * sceneAngle;     // 0x78, y: the turn of the actor
	float *  sceneSpeed;      // 0x7C
	UINT     followCount;     // 0x80, the follow segments (the actor follows another actor)
	UINT *   followStart;     // 0x84
	UINT *   followEnd;       // 0x88
	int *    followActor;     // 0x8C, the actor followed
	D3DVECTOR * followOffset; // 0x90
	UINT     turnCount;       // 0x94, keys of the turn of the actor around the vertical axis
	int *    turnValues;      // 0x98, in degrees
	UINT *   turnKeys;        // 0x9C, event frames
	int *    turnEased;       // 0xA0, 0: the value is held until the next key
	UINT     angleCount;      // 0xA4, keys of the roll of the actor (of the camera, for the first actor)
	int *    angleValues;     // 0xA8, in degrees
	UINT *   angleKeys;       // 0xAC, event frames
	int *    angleEased;      // 0xB0, 0: the value is held until the next key
	UINT     fovCount;        // 0xB4, keys of the field of view
	int *    fovValues;       // 0xB8, in degrees
	UINT *   fovKeys;         // 0xBC
	int *    fovEased;        // 0xC0
	EventCues cues;           // 0xC4, count of the sound cues (and of the entries of EventEntity::soundHandles)
	UINT     lookCount;       // 0xE8, changes of the look values of the actor
	UINT *   lookFrame;       // 0xEC
	UINT *   lookSlot;        // 0xF0, index in EventEntity::look
	int *    lookValue;       // 0xF4
	EventEffects effects;     // 0xF8, count of the entries of EventEntity::effectHandles
	UINT     voiceCount;      // 0x11C, voice lines of the player model
	UINT *   voiceStart;      // 0x120, event frame each starts on
	UINT *   voiceStop;       // 0x124, event frame each stops on
	int *    voiceAnimation;  // 0x128, player animation each starts
};

// A key of a curve (12 bytes): the parameter and the value it maps to
struct EaseKey {
	float x;
	float y;
	float unused_0x08;
};

// The screen fades of the event (0x14 bytes)
struct EventFades {
	UINT   count;
	int *  frames;      // 0x04, the event frame each fade starts on
	UINT * durations;   // 0x08, in frames
	int *  toBlack;     // 0x0C, 0 fades out from opaque, else in
	int *  white;       // 0x10, the fade colour is white, else black
};

// The sounds the event waits for (12 bytes)
struct EventSounds {
	UINT  count;
	int * frames;     // 0x04, the event frame each sound is started on
	int * list;       // 0x08
};

// An effect file of the event (8 bytes): its records, read into one list
struct EventEffect {
	BYTE pad_0x00[0x658];
	DWORD textureKey; // 0x658
	CModel * mesh;    // 0x65C
	DWORD unused_0x660;
	EventEffect ** ptrToNextOfPrev; // 0x664
	EventEffect * next; // 0x668
};
struct EventEffectList {
	EventEffect * head;
	EventEffect ** tail;
};

// The data of an event (0x1B0 bytes); FileGet(eFILETYPE_EVENT, id, 0, 0) returns it
struct EventData {
	UINT      eventId;
	int       frameCount;       // 0x04, the update stops after this many frames
	eLANGUAGE language;         // 0x08, of the texts
	BOOL      regionsFollowEye; // passed to CEventCamera::SetRegionsFollowEye
	DWORD     unused_0x10;
	BOOL      drawStageObjects;
	UINT      entityCount;      // 0x18
	EventEntityRecord * records;   // 0x1C, entityCount records
	UINT      pathCount;        // 0x20
	int *     pathPointCount;   // 0x24, by path: the number of points
	int *     pathEased;        // 0x28, by path: the parameter goes through a curve
	int *     pathTilts;        // 0x2C, by path: nonzero when an actor on it pitches with its direction
	D3DVECTOR ** pathPoints;    // 0x30, by path: the points
	DWORD **  pathValues;       // 0x34, by path: a value for each point
	EaseKey ** curves;          // 0x38, by path: the curve of an eased one (100 keys)
	UINT      spanValueCount;   // 0x3C
	UINT *    spanValues;
	UINT      motionFileCount;  // 0x44, the motions LoadMotion fetches
	UINT      extraMotionCount; // 0x48
	char **   motionNames;
	int *     motionFromEnemy;  // 0x50, by motion: 1 when it is taken from the policeman's file
	UINT *    unused_0x54;
	int *     motionEnemyIndex; // 0x58, its index there
	void **   motionHeaders;    // 0x5C, 0x18 bytes each
	Motion ** motions;          // 0x60
	UINT      kindCount;        // 0x64
	int *     isLoaded;         // 0x68, by kind: its parts are loaded
	int *     hasOutline;       // 0x6C, by kind
	int *     drawMode;         // 0x70, by kind
	UINT *    textureKeyKind;   // 0x74, by kind: the texture key SetDrawStates gives its parts (0 and 1 by kind, 2 a fixed key)
	int *     isLayered;        // 0x78, by kind
	int *     playerSlot;       // 0x7C, by kind: a player slot (negative none)
	int *     hasShadowModel;   // 0x80, by kind
	UINT *    unused_0x84;
	UINT *    partSource;       // 0x88, by kind: row of g_partSources and of the mover tables (1: the event's own parts, 2: the player's)
	int *     characterIds;     // 0x8C, by kind: a file id
	UINT *    unused_0x90;
	char **   kindNames;        // 0x94, by kind: the name of its model file
	int *     partCount;        // 0x98, by kind: the number of parts
	CModel *** parts;           // 0x9C, by kind
	CShadowModel ** shadowModels; // 0xA0, by kind
	UINT      clothCount;       // 0xA4
	CModel ** clothModels;
	CClothGrid ** clothGrids;
	UINT      lookModelCounts[3]; // 0xB0
	CModel ** lookModels[3];    // 0xBC, by slot: the models of the look values from 4 on
	UINT      sceneAnimationCount; // 0xC8
	char **   sceneAnimationNames;
	CameraAnim ** sceneAnimations; // 0xD0
	UINT      textureCount;
	DWORD *   textures;
	DWORD     unused_0xDC;
	UINT **   partTextures;     // 0xE0, by kind
	void *    binData;
	UINT      lineCounts[5];    // 0xE8, by language: the number of lines of the subtitles
	int *     lineCharacters[5]; // the character of each line (StepSubtitles reads the first of the five)
	int *     lineStyles[5];    // by language: style of each line (index in g_subtitleBoxes)
	int *     secondBoxFlags[5]; // by language: flag of each line
	int *     lineWaits[5];     // by language: frames to wait after each line
	int **    pageFrames[5];    // by language: frames of each page of each line
	UINT *    pageCounts[5];    // 0x160, by language: the pages of each line
	DWORD     charDelay;
	int       showBars;
	DWORD     unused_0x17C;
	DWORD     unused_0x180;
	char **   texts;            // 0x184, the text of each line
	EventFades fades;           // 0x188
	EventSounds soundList;      // 0x19C
	UINT      effectFileCount;
	EventEffectList * effectFiles;   // 0x1AC
};

#endif
