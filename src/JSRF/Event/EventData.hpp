/* JSRF Decompilation: JSRF/Event/EventData.hpp
The data of an event, as FileManager::readEvent builds it from the event's files (Files/EventFiles.cpp) and
CEventPlayer plays it. Every table is a count and its arrays, with one element per count in each. An
unused_0xNN is filled from the file and read by nothing.
*/

#ifndef EVENTDATA_HPP
#define EVENTDATA_HPP

#include <xtl.h>
#include "../Files/Language.hpp"

// How an actor of an event is drawn (EventData::drawMode)
enum eEVENTDRAW {
	eEVENTDRAW_BYMATERIAL,
	eEVENTDRAW_PLAIN,
	eEVENTDRAW_TOON,
	eEVENTDRAW_ADDED,      // to what is behind it
	eEVENTDRAW_SHADOW      // its shadow model alone
};

struct CModel;
struct CShadowModel;
struct CClothGrid;
struct CameraAnim;
struct EffectRecordList;
struct EventBinData;
struct Motion;

// The sounds of an actor
struct EventCues {
	UINT      count;
	UINT *    start;       // 0x04, frame it starts on
	UINT *    stop;        // 0x08, frame it stops on, 0 never
	UINT *    sound;       // 0x0C
	UINT *    volume;      // 0x10, second argument of playSound
	UINT *    unused_0x14;
	D3DVECTOR * position;  // 0x18
	int *     model;       // 0x1C, not 0: position is on a part of the actor
	int *     part;        // 0x20, that part
};

// The effects of an actor
struct EventEffects {
	UINT      count;
	UINT *    start;       // 0x04, frame it starts on
	UINT *    stop;        // 0x08, frame it stops on
	UINT *    kind;        // 0x0C, index in EventData::effectFiles
	UINT *    model;       // 0x10, not 0: position and direction are on a part of the actor
	UINT *    part;        // 0x14, that part
	D3DVECTOR * position;  // 0x18
	D3DVECTOR * direction; // 0x1C
	UINT *    unused_0x20;
};

// The course of an actor (0x12C bytes)
struct EventEntityRecord {
	UINT     unused_0x00;
	UINT     kind;            // 0x04, index in the tables by kind of EventData
	BOOL     hasPlayerModel;
	DWORD    unused_0x0C;
	DWORD    unused_0x10;
	UINT     pathCount;       // 0x14, the segments in which it moves along a path
	int *    pathIds;         // 0x18, index in the tables by path of EventData
	UINT *   pathStart;       // 0x1C, first frame
	UINT *   pathEnd;         // 0x20, last frame
	UINT     spanCount;       // 0x24
	UINT *   spanValueIndices;
	UINT *   spanStart;
	UINT *   spanEnd;
	UINT     motionCount;     // 0x34, the motions it plays
	int *    motions;         // 0x38, index in EventData::motions
	UINT *   motionStart;     // 0x3C, first frame
	UINT *   motionEnd;       // 0x40, last frame
	int *    motionLoop;      // 0x44, 1: over and over
	UINT *   motionOffset;    // 0x48, how far into the motion it starts, in frames of the event
	int *    motionRandom;    // 0x4C, 1: motionOffset is chosen at random
	UINT *   unused_0x50;
	float *  motionSpeed;     // 0x54, frames of the motion in two frames of the event
	UINT     sceneCount;      // 0x58, the segments in which a camera animation moves it
	UINT *   sceneAnimationIds;
	UINT *   sceneStart;      // 0x60, first frame
	UINT *   sceneEnd;        // 0x64, last frame
	int *    sceneFlags;      // 0x68, as CEventPlayer::sceneFlags
	UINT *   sceneFrame;      // 0x6C, frame of the animation that it starts with
	UINT *   sceneParent;     // 0x70, the actor it is placed at, 0: at scenePosition
	D3DVECTOR * scenePosition;  // 0x74
	D3DVECTOR * sceneAngle;     // 0x78, only y is used
	float *  sceneSpeed;      // 0x7C
	UINT     followCount;     // 0x80, the segments in which it goes with another actor
	UINT *   followStart;     // 0x84
	UINT *   followEnd;       // 0x88
	int *    followActor;     // 0x8C, that actor
	D3DVECTOR * followOffset; // 0x90
	UINT     turnCount;       // 0x94, the keys of its turn about the vertical axis
	int *    turnValues;      // 0x98, in degrees
	UINT *   turnKeys;        // 0x9C, frame
	int *    turnEased;       // 0xA0, 0: the value before it stays until this key
	UINT     angleCount;      // 0xA4, the keys of its roll; of the camera's for the first actor
	int *    angleValues;     // 0xA8, in degrees
	UINT *   angleKeys;       // 0xAC, frame
	int *    angleEased;      // 0xB0, as turnEased
	UINT     fovCount;        // 0xB4, the keys of the camera's field of view, of the first actor
	int *    fovValues;       // 0xB8, in degrees
	UINT *   fovKeys;         // 0xBC, frame
	int *    fovEased;        // 0xC0, as turnEased
	EventCues cues;           // 0xC4
	UINT     lookCount;       // 0xE8, the changes of its look
	UINT *   lookFrame;       // 0xEC, frame
	UINT *   lookSlot;        // 0xF0, index in EventLook::value
	int *    lookValue;       // 0xF4
	EventEffects effects;     // 0xF8
	UINT     voiceCount;      // 0x11C, the animations of its own that a player's model plays
	UINT *   voiceStart;      // 0x120, first frame
	UINT *   voiceStop;       // 0x124, last frame
	int *    voiceAnimation;  // 0x128
};

// A key of a curve
struct EaseKey {
	float x;
	float y;
	float unused_0x08;
};

// The screen fades
struct EventFades {
	UINT   count;
	int *  frames;      // 0x04, frame it starts on
	UINT * durations;   // 0x08, in frames
	int *  toBlack;     // 0x0C, 0 from the colour to the picture, else from the picture to it
	int *  white;       // 0x10, the colour: 0 black, else white
};

// The voices
struct EventSounds {
	UINT  count;
	int * frames;     // 0x04, frame it starts on
	int * list;       // 0x08
};

// The data of an event (0x1B0 bytes)
struct EventData {
	UINT      eventId;
	int       frameCount;       // 0x04, the length of the event
	eLANGUAGE language;         // 0x08, of the texts
	BOOL      regionsFollowEye; // as CEventCamera::regionsFollowEye
	DWORD     unused_0x10;
	BOOL      drawStageObjects;
	UINT      entityCount;      // 0x18
	EventEntityRecord * records;   // 0x1C, entityCount records
	UINT      pathCount;        // 0x20
	int *     pathPointCount;   // 0x24, by path: the number of points
	int *     pathEased;        // 0x28, by path: 1, its curve is used
	int *     pathTilts;        // 0x2C, by path: 1, who moves on it looks up and down with it
	D3DVECTOR ** pathPoints;    // 0x30, by path: the points
	DWORD **  pathValues;       // 0x34, by path: a value for each point (EventEntity::pathValue)
	EaseKey ** curves;          // 0x38, by path: 100 keys
	UINT      spanValueCount;   // 0x3C
	UINT *    spanValues;
	UINT      motionFileCount;  // 0x44
	UINT      extraMotionCount; // 0x48
	char **   motionNames;
	int *     motionFromEnemy;  // 0x50, by motion: 1, it is one of the policeman's
	UINT *    unused_0x54;
	int *     motionEnemyIndex; // 0x58, by motion: its number there
	void **   motionHeaders;    // 0x5C, 0x18 bytes each
	Motion ** motions;          // 0x60
	UINT      kindCount;        // 0x64
	int *     isLoaded;         // 0x68, by kind: 0, it is not drawn
	int *     hasOutline;       // 0x6C, by kind
	int *     drawMode;         // 0x70, eEVENTDRAW by kind
	UINT *    textureKeyKind;   // 0x74, by kind: 0, 1 as TextureKeyForKind, 2 a fixed texture
	int *     isLayered;        // 0x78, by kind: the first model is a CLayeredModel or a CPaintModel
	int *     playerSlot;       // 0x7C, by kind: the player whose character it is, -1 none
	int *     hasShadowModel;   // 0x80, by kind
	UINT *    unused_0x84;
	UINT *    partSource;       // 0x88, by kind: 1 the event's own models, 2 a player's, else a row of g_partSources
	int *     characterIds;     // 0x8C, by kind: the character for a player's model
	UINT *    unused_0x90;
	char **   kindNames;        // 0x94, by kind: the name of its model file
	int *     partCount;        // 0x98, by kind: the number of parts
	CModel *** parts;           // 0x9C, by kind
	CShadowModel ** shadowModels; // 0xA0, by kind
	UINT      clothCount;       // 0xA4
	CModel ** clothModels;
	CClothGrid ** clothGrids;
	UINT      lookModelCounts[3]; // 0xB0
	CModel ** lookModels[3];    // 0xBC, by slot: the models for the look values from 4 on
	UINT      sceneAnimationCount; // 0xC8
	char **   sceneAnimationNames;
	CameraAnim ** sceneAnimations; // 0xD0
	UINT      textureCount;
	DWORD *   textures;
	DWORD     unused_0xDC;
	UINT **   partTextures;     // 0xE0, by kind
	EventBinData * binData;
	UINT      lineCounts[5];    // 0xE8, by language: the number of lines of the subtitles
	int *     lineCharacters[5]; // by language; only the first is used
	int *     lineStyles[5];    // by language: index in g_subtitleBoxes
	int *     secondBoxFlags[5]; // by language: 1, window 5 for one with style 4
	int *     lineWaits[5];     // by language: frames before each line
	int **    pageFrames[5];    // by language: frames of each page of a line
	UINT *    pageCounts[5];    // 0x160, by language
	DWORD     charDelay;
	int       showBars;
	DWORD     unused_0x17C;
	DWORD     unused_0x180;
	char **   texts;            // 0x184, the text of each line
	EventFades fades;           // 0x188
	EventSounds soundList;      // 0x19C
	UINT      effectFileCount;
	EffectRecordList * effectFiles; // 0x1AC
};

#endif
