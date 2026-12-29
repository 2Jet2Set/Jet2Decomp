/* JSRF Decompilation: JSRF/Musashi.hpp
Types of the object at 0x0005F180: CMusashi, the graphics
and input host (Musashi.cpp), and the particle system behind it
(CParticleSystem.cpp).
CMusashi is declared in CMusashi.hpp.
*/

#ifndef MUSASHI_HPP
#define MUSASHI_HPP

#include <string.h>
#include "Mission/RacePathManager.hpp" // CRumble (rumble player), g_fogEnable
#include "Core/CBatchBuffer.hpp" // g_textureOps, g_texIndexPerStage
#include "Files/EffectAndStageObjFiles.hpp" // g_effectKinds
#include "../MUSASHI/MMath.hpp"
#include "../MUSASHI/MMatrix.hpp"
#include "Effect/CEffectManager.hpp"
#include "Effect/ParticleParams.hpp"

#include "../MUSASHI/MGLCLASS.hpp"

#include "../MUSASHI/CQuadBuffer.hpp"

#include "../MUSASHI/ISoundSystem.hpp"
extern ISoundSystem * g_soundSystem;
HRESULT StartADX();
HRESULT __stdcall CreateSoundSystem(DWORD window, IUnknown * * out, IUnknown * outer);
int ShutdownAdx();

HRESULT __stdcall MGameGLCreate(CMGameGL * * out);
HRESULT __stdcall MGameGL_Initialize(MGLCLASS * settings, CMGameGL * * out);
HRESULT __stdcall CreateDrawFactory(CMGameGL * gameGL, CDrawFactory * * out);


#include "../MUSASHI/CMGameGLFont.hpp"

struct CQuadBatch;
extern CQuadBatch * g_quadBatch;
#include "../MUSASHI/CGammaRamp.hpp"

#include "../MUSASHI/CVertexBuffer.hpp"

#include "../MUSASHI/InputInterfaces.hpp"
extern IInputManager * g_inputManager;
#include "Input/PadState.hpp"

// A quad of a system of kind 2 (0x20 bytes)
struct QuadVertex {
	D3DVECTOR position;
	int       angle;
	DWORD     colour;
	int       number;     // the index of the quad in the buffer
	float     width;
	float     height;
};

// 0 while ReadControllers reads the controllers anew, 1 when it had to make the manager again
extern int g_inputManagerRecreated;

// A corner of a quad
struct QuadCorner {
	float x;
	float y;
	float z;
	float u;
	float v;
};
// The corners of the unit quad, each with its corner of the texture. The copy in the quad buffer gets its
// texture coordinates from the frame.
extern const QuadCorner g_unitQuad[4];

// A point of a system of kind 0 (0x10 bytes)
struct PointVertex {
	D3DVECTOR position;
	DWORD     colour;
};

// A quaternion, in the order w, x, y, z
struct Quat {
	float w;
	float x;
	float y;
	float z;
};

// A corner of a triangle (0x18 bytes)
struct TriangleVertex {
	float x;
	float y;
	float z;
	DWORD colour;
	float u;
	float v;
};

struct CModel;
struct Motion;

// The number of the next system
extern int g_systemCounter;
// The corners of the unit quad
extern D3DVECTOR g_unitQuadOffsets[4];
// Scratch of EmitParticle: the random frame or angle of a new particle
extern USHORT g_particleRandom;

// A particle (0x88 bytes)
struct Particle {
	D3DVECTOR position;
	D3DVECTOR direction;
	float  speed;
	float  accel;
	D3DVECTOR velocity;     // speed times the direction at the start
	int    life;        // in frames, -1 for ever
	int    age;
	float  radius;
	float  angles[3];
	float  baseAngles[3];
	float  spin[3];
	float  spinAccel[3];
	int    yaw;        // heading of the direction, for params.facing 2
	int    pitch;        // its pitch
	int    trailLength;        // number of points
	float  trailScale;
	D3DVECTOR * trail;   // the last positions, a ring of trailLength
	USHORT trailNext;        // the slot to write next
	USHORT trailCount;        // slots in use
	USHORT frameLength;        // frames per frame of the texture, 0: it stands still
	float  frame;        // frame of the model's animation
	Particle(D3DVECTOR pos, D3DVECTOR dir, float speed) {
		memset(this, 0, sizeof(Particle));
		this->speed = speed;
		this->position = pos;
		this->direction = dir;
		this->velocity.x = speed * this->direction.x;
		this->velocity.y = speed * this->direction.y;
		this->velocity.z = speed * this->direction.z;
	}
};

// The particles of one effect (vtable 0x001CB040), a child of CEffectManager or of the system it is linked to
// Layout: stand-in (three stretches of the object held as byte arrays named by offset; what they are is not known)
struct CParticleSystem : CActBase {
	enum {
		STATE_NEW,
		STATE_BEFORE_EVENT, // made before one
		STATE_IN_EVENT      // made in one
	};

	BYTE      unused_0x44[4];
	CVertexBuffer * vertexBuffer;       // 0x48: the points of kind 0, the triangles of kind 1
	int       aliveCount;            // 0x4C
	int       startDelay;      // 0x50: calls of DrawListDefault until the system starts
	int       age;            // 0x54: frames
	float     targetBlend;            // 0x58: how far the particles are on their way to targetPositions, 0 to 1
	D3DVECTOR * targetPositions;          // 0x5C: a place for each age, or NULL
	D3DVECTOR startPosition; // 0x60
	PointVertex * points;      // 0x6C: kind 0
	QuadVertex * quadVertices;   // 0x70: kind 2
	QuadCorner * quadCorners;     // 0x74: kind 2, four per particle
	TriangleVertex * triangleVertices;   // 0x78: kind 1, six per particle
	float *   sortKeys;            // 0x7C: the distance from the camera of each particle that is drawn
	int *     sortOrder;            // 0x80: and its index
	float *   windFactors;     // 0x84: how much of params.wind moves a particle
	float *   sizeOffsets;             // 0x88: a particle's own part of its size, three axes
	BYTE *    baseFrames;            // 0x8C: the frame of the texture a particle starts with
	int       sortCount;            // 0x90: length of the two
	float     cameraMatrix[16];     // 0x94: stored by DrawListDefault
	float     inverseRotation[16];     // 0xD4: the inverse of its rotation; turns things to the camera
	int       collideX;     // 0x114: the particles bounce off the walls across that axis
	int       collideY;     // 0x118
	int       collideZ;     // 0x11C
	float     spawnAngle;           // 0x120: the last angle of RandomSpawnPosition
	int       blendsSettings;           // 0x124: goes from paramsStart to paramsEnd by settingsBlend
	int       wallCount;           // 0x128
	struct {
		int   id;
		float value;
	}         walls[6];      // 0x12C: the axis and the place on it
	int       drawnSinceUpdate;     // 0x15C: draws since the last frame, -1 before the first
	float     distanceFade;     // 0x160: 1 up to fadeNear, 0 from fadeFar on; scales the alpha
	int       state;           // 0x164: 0 new, 1 made before an event, 2 made in one; DrawListEvent does not draw 1
	int       regionHandle;           // 0x168: the stage region it was last in, -1 for none
	int       savedFogEnable;           // 0x16C: g_fogEnable from before the drawing
	int       handle;           // 0x170: number of the system
	int       linkedHandle;           // 0x174: the next system of the effect, 0 for none
	int       madeOnAction;           // 0x178: made by CreateEffectOn; nothing reads it
	ParticleParams params;     // 0x17C
	ParticleParams paramsStart; // 0x7E8
	ParticleParams paramsEnd;   // 0xE54
	BYTE      pad_0x14C0[0xC];
	int       emitDuration;     // 0x14CC: frames in which it makes particles, -1 for ever, 0 after StopEmission
	int       emitElapsed;     // 0x14D0: how many of them are over
	Particle * * particles;     // 0x14D4: params.count of them, NULL when free
	D3DVECTOR * previousPositions;        // 0x14D8: where each particle was a frame ago
	float *   previousRadii;     // 0x14DC: and its radius then
	float     rotation[4];     // 0x14E0: degrees about x, y, z and about params.direction
	float     rotationSpeed[4];     // 0x14F0: grows by params.rotationAccel each frame
	float     directionTurn[3];     // 0x1500: degrees that params.direction is turned by for a new particle
	float     directionTurnSpeed[3];     // 0x150C: grows by params.directionTurnAccel each frame
	int       enabled;          // 0x1518: always 1
	float     settingsBlend;          // 0x151C: 0 paramsStart, 1 paramsEnd
	int       emissionStopped;     // 0x1520: no new particles (SetEmissionStopped)
	int       effectKind;          // 0x1524: index into g_effectKinds
	float     radius;                  // g_effectKinds[effectKind].radius
	int       agesOutOfView;          // 0x152C: flag 1 of the kind: it goes on while it is not drawn
	int       culledBySphere;          // 0x1530: flag 2 of the kind: not drawn when its sphere is out of view
	BYTE      pad_0x1534[0x10];
	float     fadeNear;     // 0x1544: 800
	float     fadeFar;     // 0x1548: 1200
	CModel *      mesh;       // 0x154C: kind 3, params.mesh
	Motion *        meshFrames;     // 0x1550: params.meshFrames
	int       memorySize;     // 0x1554: what it adds to the memory of all systems

	CParticleSystem(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, ParticleParams * settings, ParticleParams * endSettings, int size);
	virtual ~CParticleSystem();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void Exec0FreezeCam();
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void Exec0UncoveredPause();
	virtual void DrawListUncoveredPause(unsigned phase);
	void Allocate();
	void SetParams(ParticleParams params);
	void SetQuad(int quad, int index);
	void SetTriangleUVs(int quad, int index);
	int  UpdateDistanceFade();
	void SetMeshLight();
	int  EmitParticle();
	void MakeQuad(TriangleVertex * out, D3DVECTOR * center, D3DVECTOR * corners, float scale, float unused, DWORD colour);
	void MakeQuadFromAxes(TriangleVertex * out, D3DVECTOR * center, D3DVECTOR * axes, DWORD colour);
	void DrawPointSprites();
	void DrawQuads();
	void DrawTriangles();
	void DrawMeshes();
	int  FindWallHit(int axis, float current, float previous, float * out, float radius, float previousRadius);
	void Sort(int descending, int low, int high);
	void BlendSettings();
	void AgeParticles();
	DWORD ParticleColour(int index);
	float ParticleSize(int index, int axis);
	D3DVECTOR RandomSpawnPosition(D3DVECTOR direction);
	void CollectVisible();
	D3DVECTOR Perpendicular(D3DVECTOR v);
	Quat AxisAngle(D3DVECTOR axis, float angle);
};

UINT getMissionFlags5Inverted();

// The effects by handle; without a manager they do nothing and return 0
void __cdecl SetEffectPosition(int handle, D3DVECTOR * position);
void __cdecl SetEffectDirection(int handle, D3DVECTOR * direction);
void __cdecl StopEffectEmission(int handle);
void __cdecl EndEffect(int handle);
void __cdecl EndEffectGroup(int group);
void __cdecl EndAllEffects();
int __cdecl MakeEventEffect(struct ParticleParams * settings, D3DVECTOR * position, D3DVECTOR * direction);
int __cdecl MakeEffect(int kind, D3DVECTOR * position, int * angles);
int __cdecl MakeEffectOn(eACTID id, int kind, D3DVECTOR * position, int * angles);

// Source and destination factor by params.blendMode
extern const UINT g_blendFactors[3][2];

// The quads that all systems of kind 2 draw with
extern CQuadBuffer * g_effectQuads;
// The last answer of CEffectManager::IsOver
extern int g_effectOver;

#endif
