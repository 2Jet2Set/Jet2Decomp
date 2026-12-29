/* JSRF Decompilation: JSRF/Effect/ParticleParams.hpp
The settings of a particle system: a record of an effect file, which the loaders link into a
list, and the block that CParticleSystem runs on. */

#ifndef PARTICLEPARAMS_HPP
#define PARTICLEPARAMS_HPP

#include <xtl.h>

struct CModel;
struct Motion;

// What a particle is drawn as (ParticleParams::kind)
enum ePARTICLEDRAW {
	ePARTICLEDRAW_POINTS,
	ePARTICLEDRAW_TRIANGLES, // made QUADS by the constructor
	ePARTICLEDRAW_QUADS,
	ePARTICLEDRAW_MESHES
};

// How a size or a colour moves on to the next
enum ePARTICLECURVE {
	ePARTICLECURVE_LINEAR,
	ePARTICLECURVE_SINE,   // quick at first
	ePARTICLECURVE_COSINE  // slow at first
};

// What a quad is turned to (ParticleParams::facing)
enum ePARTICLEFACING {
	ePARTICLEFACING_CAMERA    = 1,
	ePARTICLEFACING_DIRECTION      // the way the particle goes
};

// 0x66C bytes, copied from the file as they are but for the key, the model, the animation and the
// link, which the loaders fill (EffectModels.cpp). A system holds the block three times (SetParams
// gets it by value): the settings in force (0x17C) and, for a system that changes over time, those
// it starts from (0x7E8) and ends with (0xE54); BlendSettings blends the two into the first.
// The four paths are those of the files that the settings were made from, as the effect files show; nothing in the game
// reads them.
struct ParticleParams {
	// Bits of meshFlags; with any of them the models are lit
	enum {
		MESH_BOTH_SIDES = 1 << 1 // drawn without culling
	};

	char      settingsPath[0x100];      // 0x00, a .txt
	D3DVECTOR position;                 // 0x100
	D3DVECTOR direction;                // 0x10C, normalized by the copy
	D3DVECTOR wind;                     // 0x118, blended
	D3DVECTOR unused_0x124[2];          // two places or directions
	float     sizes[9];                 // 0x13C, blended: [0], [1], [3], [4], [6] and [7]
	float     sizeRange[3];             // 0x160
	int       colours[12];              // 0x16C, blended
	int       sizeTimes[4][3];          // 0x19C, the keyframe times of the size, per axis
	int       sizeModes[2][3];          // 0x1CC, how the size moves between them (ePARTICLECURVE)
	int       colourTimes[4];           // 0x1E4, the keyframe times of the colour
	int       colourModes[2];           // 0x1F4, how the colour moves between them
	float     spawnRadius;              // 0x1FC, blended
	float     spawnRange[3];            // 0x200, two ranges: from spawnRadius to [0], from [1] to [2]
	DWORD     unused_0x20C;             // 0 in every file
	int       emitRate;                 // 0x210, blended (with trailLength: the number of particles)
	int       emitDuration;             // 0x214
	float     spread;                   // 0x218, blended
	int       life;                     // 0x21C, blended
	float     speed;                    // 0x220, blended
	float     speedRange;               // 0x224
	float     inheritMotion;            // 0x228
	float     accel;                    // 0x22C
	float     gravity;                  // 0x230
	float     bounce;                   // 0x234
	float     windFactor;               // 0x238
	int       frameColumns;             // 0x23C, columns of the frames in the texture
	int       frameCount;               // 0x240
	int       frameLength;              // 0x244, blended
	int       randomFrame;              // 0x248
	int       count;                    // 0x24C, number of particles
	int       collide;                  // 0x250
	int       blendMode;                // 0x254, index of the blend factors in g_blendFactors
	int       trailMode;                // 0x258, 0: the trail is a line from the last position, else the recorded trail
	int       trailLength;              // 0x25C, blended
	float     trailScale;               // 0x260, blended
	int       kind;                     // 0x264, ePARTICLEDRAW
	float     floorFriction;            // 0x268, blended
	int       randomAngle;              // 0x26C
	float     rotationSpeed[4];         // 0x270
	float     rotationAccel[4];         // 0x280
	float     baseAngles[3];            // 0x290
	float     spin[3];                  // 0x29C
	float     spinAccel[3];             // 0x2A8
	float     directionTurnSpeed[3];    // 0x2B4
	float     directionTurnAccel[3];    // 0x2C0
	float     bounceRange;              // 0x2CC, blended
	int       trailFade;                // 0x2D0, blended
	float     windFactorRange;          // 0x2D4
	float     sizeScale;                // 0x2D8, blended
	int       startDelay;               // 0x2DC
	char      texturePath[0x100];       // 0x2E0, a .jtx
	char      modelPath[0x100];         // 0x3E0, a .mdb, for kind 3
	char      motionPath[0x100];        // 0x4E0, a .jbm, if there is one
	int       loopFrames;               // 0x5E0
	int       spreadByDistance;         // 0x5E4
	int       radialSpawn;              // 0x5E8
	int       facing;                   // 0x5EC, 1: inverseRotation follows the position, 2: faces the direction
	int       alignToCamera;            // 0x5F0, nonzero: inverseRotation is applied
	int       secondBuffer;             // 0x5F4, 1: the mesh is made with an outline
	int       stage1Textured;           // 0x5F8
	int       localSpace;               // 0x5FC
	int       loopMeshFrames;           // 0x600
	int       meshFlags;                // 0x604, MESH_
	UINT      lifeRange;                // 0x608
	UINT      emitDurationRange;        // 0x60C
	float     accelRange;               // 0x610
	int       startDelayRange;          // 0x614
	UINT      trailLengthRange;         // 0x618
	float     trailScaleRange;          // 0x61C
	UINT      frameLengthRange;         // 0x620
	float     spinRange[3];             // 0x624
	float     spinAccelRange[3];        // 0x630
	float     baseAnglesRange[3];       // 0x63C
	int       uniformSize;              // 0x648
	UINT      textureIndex;             // 0x64C, of the texture in the file
	UINT      meshIndex;                // 0x650, of the mesh and its animation in the file
	int       motionIndex;              // 0x654, -1 without a motion; the motion is bound by meshIndex
	UINT      textureKey;               // 0x658
	CModel * mesh;                      // 0x65C
	Motion * meshFrames;                // 0x660
	DWORD     unused_0x664;
	ParticleParams * next;              // 0x668, the settings of the system linked after this one
};

#endif
