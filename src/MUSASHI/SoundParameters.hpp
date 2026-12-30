/* JSRF Decompilation: MUSASHI/SoundParameters.hpp
What the game asks a sound for, or asks it to tell: the members that flags name. */

#ifndef SOUNDPARAMETERS_HPP
#define SOUNDPARAMETERS_HPP

#include <xtl.h>

struct EffectBlock;

// DS3DLISTENER with the vectors of Direct3D
struct Listener3DBlock {
	DWORD     size;          // 0x00
	D3DVECTOR position;      // 0x04
	D3DVECTOR velocity;      // 0x10
	D3DVECTOR orientFront;   // 0x1C
	D3DVECTOR orientTop;     // 0x28
	float     distanceFactor;   // 0x34
	float     rolloffFactor;    // 0x38
	float     dopplerFactor;    // 0x3C
};

// DS3DBUFFER with the vectors of Direct3D
struct Buffer3DBlock {
	DWORD     size;          // 0x00
	D3DVECTOR position;      // 0x04
	D3DVECTOR velocity;      // 0x10
	DWORD     insideConeAngle;    // 0x1C
	DWORD     outsideConeAngle;   // 0x20
	D3DVECTOR coneOrientation;    // 0x24
	LONG      coneOutsideVolume;  // 0x30
	float     minDistance;        // 0x34
	float     maxDistance;        // 0x38
	DWORD     mode;               // 0x3C
	float     distanceFactor;     // 0x40
	float     rolloffFactor;      // 0x44
	float     dopplerFactor;      // 0x48
};

// The members that count, in the flags of SoundParameters. From POSITION to MODE they are the members of block3D: a
// listener has the first group, a buffer the second and the listener's three factors with their bits too.
enum {
	SOUND_PARAM_NOT_IMPLEMENTED = 0x1,          // E_NOTIMPL
	SOUND_PARAM_VOLUME = 0x2,
	SOUND_PARAM_FREQUENCY = 0x4,
	SOUND_PARAM_POSITION = 0x8,
	SOUND_PARAM_VELOCITY = 0x10,

	SOUND_PARAM_ORIENTATION = 0x20,
	SOUND_PARAM_DISTANCE_FACTOR = 0x40,
	SOUND_PARAM_ROLLOFF_FACTOR = 0x80,
	SOUND_PARAM_DOPPLER_FACTOR = 0x100,
	SOUND_PARAM_LISTENER_3D = 0x1F8,            // all of them

	SOUND_PARAM_CONE_ANGLES = 0x20,
	SOUND_PARAM_CONE_ORIENTATION = 0x40,
	SOUND_PARAM_CONE_OUTSIDE_VOLUME = 0x80,
	SOUND_PARAM_MIN_DISTANCE = 0x100,
	SOUND_PARAM_MAX_DISTANCE = 0x200,
	SOUND_PARAM_MODE = 0x400,
	SOUND_PARAM_BUFFER_3D = 0x7F8,              // all of them

	SOUND_PARAM_BLOCK_KIND = 0x800,
	SOUND_PARAM_FADE_STEP = 0x1000,
	SOUND_PARAM_LOOP_COUNT = 0x2000,
	SOUND_PARAM_LOOP_START = 0x4000,
	SOUND_PARAM_LOOP_END = 0x8000,
	SOUND_PARAM_I3DL2 = 0x10000,                // block
	SOUND_PARAM_EFFECTS = 0x20000,
	SOUND_PARAM_LOOPS_PLAYED = 0x400000,
	SOUND_PARAM_END_POSITION = 0x800000,
	SOUND_PARAM_START_POSITION = 0x1000000,
	SOUND_PARAM_IN_BYTES = 0x2000000,           // the positions, else they are in milliseconds
	SOUND_PARAM_DEFERRED = 0x80000000           // apply them with the next update
};

// The members of block that count, in blockMask
enum {
	I3DL2_BUFFER_DIRECT = 0x1,
	I3DL2_BUFFER_DIRECT_HF = 0x2,
	I3DL2_BUFFER_ROOM = 0x4,
	I3DL2_BUFFER_ROOM_HF = 0x8,
	I3DL2_BUFFER_ROOM_ROLLOFF = 0x10,
	I3DL2_BUFFER_OBSTRUCTION_HF = 0x20,
	I3DL2_BUFFER_OBSTRUCTION_LF_RATIO = 0x40,
	I3DL2_BUFFER_OCCLUSION_HF = 0x80,
	I3DL2_BUFFER_OCCLUSION_LF_RATIO = 0x100,
	I3DL2_BUFFER_ALL = 0x1FF,

	I3DL2_LISTENER = 0x40000000,                // block is a DSI3DL2LISTENER, else it is a DSI3DL2BUFFER
	I3DL2_LISTENER_ROOM = I3DL2_LISTENER | 0x1,
	I3DL2_LISTENER_ROOM_HF = I3DL2_LISTENER | 0x2,
	I3DL2_LISTENER_ROOM_ROLLOFF = I3DL2_LISTENER | 0x4,
	I3DL2_LISTENER_DECAY_TIME = I3DL2_LISTENER | 0x8,
	I3DL2_LISTENER_DECAY_HF_RATIO = I3DL2_LISTENER | 0x10,
	I3DL2_LISTENER_REFLECTIONS = I3DL2_LISTENER | 0x20,
	I3DL2_LISTENER_REFLECTIONS_DELAY = I3DL2_LISTENER | 0x40,
	I3DL2_LISTENER_REVERB = I3DL2_LISTENER | 0x80,
	I3DL2_LISTENER_REVERB_DELAY = I3DL2_LISTENER | 0x100,
	I3DL2_LISTENER_DIFFUSION = I3DL2_LISTENER | 0x200,
	I3DL2_LISTENER_DENSITY = I3DL2_LISTENER | 0x400,
	I3DL2_LISTENER_HF_REFERENCE = I3DL2_LISTENER | 0x800,
	I3DL2_LISTENER_ALL = I3DL2_LISTENER | 0xFFF
};

enum { SOUND_BLOCK_I3DL2 = 3 };                 // the only kind there is
enum { SOUND_VOLUME_FULL = 10000 };             // volumes and fades are fractions of it

struct SoundParameters {
	DWORD            size;                // 0x00
	DWORD            flags;               // 0x04 SOUND_PARAM_*
	DWORD            unused_0x08;         // 0x08
	int              volume;              // 0x0C a fraction of the volume range
	DWORD            frequency;           // 0x10
	DWORD            supportedBlockKind;  // 0x14
	DWORD            fadeStep;            // 0x18 by each update
	DWORD            loopCount;           // 0x1C INFINITE for ever
	DWORD            loopStart;           // 0x20
	DWORD            loopEnd;             // 0x24 0 for the end of the data
	DWORD            loopsPlayed;         // 0x28
	DWORD            startPosition;       // 0x2C
	DWORD            endPosition;         // 0x30 0 for the end of the data
	DWORD            blockKind;           // 0x34 SOUND_BLOCK_I3DL2
	DWORD            blockMask;           // 0x38 I3DL2_*
	void *           block;               // 0x3C
	EffectBlock *    effects;             // 0x40
	void *           block3D;             // 0x44 a Listener3DBlock or a Buffer3DBlock
};

#endif
