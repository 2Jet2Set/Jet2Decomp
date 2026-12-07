/* JSRF Decompilation: MUSASHI/SoundParameters.hpp
A request to a sound object (0x48 bytes): the game fills it and hands it through the sound system and a manager to
the object's slot 7 (SoundBufferPlayback), which applies the parts its flags select. */

#ifndef SOUNDPARAMETERS_HPP
#define SOUNDPARAMETERS_HPP

#include <xtl.h>

struct EffectBlock;

// The first 3D block of the object (+0x15C, 0x40 bytes), and the one it hands out: DS3DLISTENER.
struct Listener3DBlock {
	DWORD     size;          // 0x00 0x40
	D3DVECTOR position;      // 0x04
	D3DVECTOR velocity;      // 0x10
	D3DVECTOR orientFront;   // 0x1C
	D3DVECTOR orientTop;     // 0x28
	float     distanceFactor;   // 0x34
	float     rolloffFactor;    // 0x38
	float     dopplerFactor;    // 0x3C
};

// The second 3D block of the object (+0x19C, 0x4C bytes): DS3DBUFFER.
struct Buffer3DBlock {
	DWORD     size;          // 0x00 0x4C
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

struct SoundParameters {
	DWORD            size;                // 0x00 0x48
	DWORD            flags;               // 0x04
	DWORD            unused_0x08;            // 0x08
	int              volume;              // 0x0C in 1/10000 (flag 0x2)
	DWORD            frequency;           // 0x10 (flag 0x4)
	DWORD            playbackKind_MAYBE;  // 0x14 FillParams hands out 3 for flag 0x800
	DWORD            fadeStep;            // 0x18 the level a fade moves by each update (flag 0x1000)
	DWORD            loopCount;           // 0x1C how often the sound plays, -1 for ever (flag 0x2000)
	DWORD            loopStart;           // 0x20 milliseconds, or bytes with flag 0x2000000 (flag 0x4000)
	DWORD            loopEnd;             // 0x24 as loopStart, 0 for the end of the data (flag 0x8000)
	DWORD            loopsPlayed;         // 0x28 how often the loop has played (flag 0x400000)
	DWORD            startPosition;       // 0x2C where playing starts, in the unit of loopStart (flag 0x1000000)
	DWORD            endPosition;         // 0x30 where it ends, 0 for the end of the buffer (flag 0x800000)
	DWORD            blockKind;           // 0x34 3: the block at +0x3C holds I3DL2 entries (flag 0x10000)
	DWORD            blockMask;           // 0x38 mask of the entries wanted from the block at +0x3C
	void *           block;               // 0x3C a DSI3DL2LISTENER (mask bit 0x40000000) or a DSI3DL2BUFFER
	EffectBlock * effects;            // 0x40 the effect block (flag 0x20000)
	void *           block3D;             // 0x44 a Listener3DBlock or a Buffer3DBlock (flags 0x7F8)
};

#endif
