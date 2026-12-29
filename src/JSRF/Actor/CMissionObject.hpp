/* JSRF Decompilation: JSRF/Actor/CMissionObject.hpp
CMissionObject (vtable 0x001CDFF0), the action behind an enemy, which runs the machine of its kind, and
CMissionMember (vtable 0x001CE1B8), a member of its list.
*/

#ifndef CMISSIONOBJECT_HPP
#define CMISSIONOBJECT_HPP

#include "../Mission/MissionPlayerState.hpp" // MissionObjectNode, MissionPlayerState
#include "../../MUSASHI/MMatrix.hpp"

struct CAttackMachine;
struct CMissionComponent;
struct CMissionObject;

// Three 16-bit angles in 32 bits each, copied as a structure
struct Angles {
	int x;
	int y;
	int z;
};

// The region of a mission object in its stage data, read by the test of its
// regionKind (g_regionTests), each in its own shape
union MissionRegion {
	D3DVECTOR corners[4];   // IsInQuadRegion: four corners around the object
	struct {
		int   angle;        // IsInSectorRegion: the widest angle from the heading
		float radius;
	} sector;
	float     radius;       // IsInCircleRegion
	D3DVECTOR segment[2];   // HasCrossedRegion, HasCrossedRegionOneWay: the line to cross
};

// What an enemy makes a sound for, the events of CMissionObject::callback
enum eENEMYSOUND {
	eENEMYSOUND_WALK,               // one walks, or the tank drives
	eENEMYSOUND_WALKTWO,            // two or three do
	eENEMYSOUND_WALKMANY,
	eENEMYSOUND_BLOWUP,
	eENEMYSOUND_GUN,
	eENEMYSOUND_GUNHITS,
	eENEMYSOUND_NOTICE        = 8,  // the player comes into the region
	eENEMYSOUND_RAISE         = 10, // raises the weapon or the arm
	eENEMYSOUND_ATTACK        = 12,
	eENEMYSOUND_REST          = 15,
	eENEMYSOUND_HIT,
	eENEMYSOUND_BEATEN,
	eENEMYSOUND_DIVELANDING,
	eENEMYSOUND_ARMOUROFF,
	eENEMYSOUND_LIGHTTURNS,
	eENEMYSOUND_WARNINGSHOT   = 24, // above the player
	eENEMYSOUND_SHOT,               // at the player, and the flame of CFireKaijin
	eENEMYSOUND_CARENGINE     = 30,
	eENEMYSOUND_CARSCRAPES,
	eENEMYSOUND_CARSTOPS,
	eENEMYSOUND_CARWRECK,
	eENEMYSOUND_CARBLOWUP,
	eENEMYSOUND_FLY,
	eENEMYSOUND_HOVER,
	eENEMYSOUND_FIRE,               // a missile, the cannon or the gun of the light
	eENEMYSOUND_ARMMOVES,
	eENEMYSOUND_ARMHITS,
	eENEMYSOUND_TURRETTURNS,
	eENEMYSOUND_TANKSTOPS,
	eENEMYSOUND_FOOTUP        = 46,
	eENEMYSOUND_FOOTDOWN,
	eENEMYSOUND_FOOT,               // goes with each foot
	eENEMYSOUND_OPENLAUNCHER,
	eENEMYSOUND_LAUNCHBOMBS,
	eENEMYSOUND_CHARGE        = 53,
	eENEMYSOUND_SHOCKRING,
	eENEMYSOUND_TRAINRUNS,
	eENEMYSOUND_TRAINSTANDS,
	eENEMYSOUND_TRAINFAR,
	eENEMYSOUND_TRAINEFFECT,
	eENEMYSOUND_RIBBON,
	eENEMYSOUND_TRAINGUN,
	eENEMYSOUND_TRAINGUNOPENS,
	eENEMYSOUND_TRAINSHOT,
	eENEMYSOUND_TRAILSTART    = 64,
	eENEMYSOUND_BLASTSTART,
	eENEMYSOUND_BLAST,
	eENEMYSOUND_TRAIL,
	eENEMYSOUND_PUNCH,
	eENEMYSOUND_RAMMEDONCE,
	eENEMYSOUND_RAMMEDTWICE,
	eENEMYSOUND_TAGGED1,            // a tenth of its tag is painted, or seven
	eENEMYSOUND_TAGGED2             // four tenths are
};

// Where the motion of an enemy's animation is (animationPhase)
enum eANIMATIONPHASE {
	eANIMATIONPHASE_START,
	eANIMATIONPHASE_PLAYS,
	eANIMATIONPHASE_OVER
};

// The flags of a mission object. The other bits belong to the kinds, which name their own.
enum eOBJECTFLAG {
	eOBJECTFLAG_WAITS    = 1 <<  0, // for the player
	eOBJECTFLAG_CHASES   = 1 <<  1,
	eOBJECTFLAG_STAYS    = 1 <<  3, // while its members attack
	eOBJECTFLAG_LEAVES   = 1 <<  4,
	eOBJECTFLAG_OVER     = 1 <<  5,
	eOBJECTFLAG_INPLACE  = 1 <<  6,
	eOBJECTFLAG_INAIR    = 1 <<  7,
	eOBJECTFLAG_HIDDEN   = 1 <<  8,
	eOBJECTFLAG_ATWALL   = 1 <<  9,
	eOBJECTFLAG_SAMEWAY  = 1 << 10, // as the player goes
	eOBJECTFLAG_WAKES    = 1 << 11, // as if the player were in its region, once
	eOBJECTFLAG_BEATEN   = 1 << 13,
	eOBJECTFLAG_TAGGABLE = 1 << 14,
	eOBJECTFLAG_PAINTED  = 1 << 16,
	eOBJECTFLAG_INCHASE  = 1 << 17, // until it gives up the chase
	eOBJECTFLAG_ITSTURN  = 1 << 31  // to attack
};

// The flags of a member of a mission object
enum eMEMBERFLAG {
	eMEMBERFLAG_WAITS      = 1 <<  0, // for the player
	eMEMBERFLAG_ATTACKS    = 1 <<  1,
	eMEMBERFLAG_TOUCHED    = 1 <<  2, // by the player
	eMEMBERFLAG_LEAVES     = 1 <<  4,
	eMEMBERFLAG_OVER       = 1 <<  5,
	eMEMBERFLAG_INPLACE    = 1 <<  6, // near its place in the formation
	eMEMBERFLAG_INAIR      = 1 <<  7,
	eMEMBERFLAG_HIDDEN     = 1 <<  8,
	eMEMBERFLAG_ATWALL     = 1 <<  9,
	eMEMBERFLAG_ARMOURED   = 1 << 12, // its tag cannot be painted
	eMEMBERFLAG_BEATEN     = 1 << 13,
	eMEMBERFLAG_LIES       = 1 << 15, // and its tag can be painted
	eMEMBERFLAG_OUTOFVIEW  = 1 << 18,
	eMEMBERFLAG_STAYSDOWN  = 1 << 20, // dropped by a boost
	eMEMBERFLAG_THROWN     = 1 << 21,
	eMEMBERFLAG_FATALFALL  = 1 << 22,
	eMEMBERFLAG_BOUNCED    = 1 << 23,
	eMEMBERFLAG_GETSUP     = 1 << 24,
	eMEMBERFLAG_DIVES      = 1 << 25, // or lies after it
	eMEMBERFLAG_CLINGS     = 1 << 26, // to the player
	eMEMBERFLAG_OVERLAY    = 1 << 27, // animation 9 over standing and walking; nothing sets it
	eMEMBERFLAG_ONOBJECT   = 1 << 28, // not on the stage
	eMEMBERFLAG_CALLEDBACK = 1 << 31  // to its place
};

// A member of a mission object. Some classes have it as a second base, at 0x44.
struct CMissionMember {
	D3DVECTOR     position;        // 0x04
	Angles    angles;          // 0x10
	float         speed;           // 0x1C
	float         fall;            // 0x20, added to the height each frame
	D3DVECTOR     aimPoint;                  // 0x24
	float         distance;        // 0x30, to the player
	Sphere        sphere;        // 0x34, of the model
	float         light;        // 0x44
	int           soundHandle;        // 0x48
	UINT          flags;           // 0x4C, eMEMBERFLAG
	DWORD         memberIndex;        // 0x50
	int           point;           // 0x54, a point of CPointRegistry and CMissionGeometry, -1 for none
	int           releasePoint;     // 0x58
	int           pickupSpawned;        // 0x5C
	D3DVECTOR     origin;          // 0x60
	CMissionObject * owner;  // 0x6C
	CMissionMember * prev;      // 0x70
	CMissionMember * next;      // 0x74

	// Behind prev, or as the first
	virtual void AddToOwner(CMissionMember * prev, CMissionObject * owner, DWORD index);
	virtual void RemoveFromOwner();
};

struct RouteStep;

struct CMissionObject : CActBase {
	D3DVECTOR position;       // 0x44, at the start home
	Angles    angles;       // 0x50, the heading, at the start homeAngles
	float     speed;       // 0x5C, along the heading
	float     verticalSpeed;       // 0x60, it falls when negative
	int       startNode;       // 0x64, where in the graph the route starts
	DWORD     timer;       // 0x68, counts the frames of a state
	int       attacksLeft;       // 0x6C, that may still be ordered
	float     playerDistance;       // 0x70
	D3DVECTOR movement;       // 0x74, in this frame
	D3DVECTOR home;       // 0x80, where it was made
	Angles    homeAngles;       // 0x8C
	int       memberCount;       // 0x98, from the record, at most 5 with a route
	UINT      kind;           // 0x9C, eENEMY or eMISSIONOBJECTKIND
	int       regionKind;       // 0xA0, by g_regionTests, 5 for none
	UINT      flags;          // 0xA4, eOBJECTFLAG
	D3DVECTOR * target;     // 0xA8, the player, or the followPoint of the object before
	D3DVECTOR followPoint;   // 0xAC, for the object after it in the chain
	int       targetNode;       // 0xB8, where in the graph the route ends, or -1
	RouteStep * route;       // 0xBC, a ring, from MakeStepRing
	DWORD     unused_0xC0;
	RouteStep * routeBuffer;       // 0xC4, the same ring, which the destructor frees
	D3DVECTOR * formation;     // 0xC8, the places of the members
	MissionRegion * region;       // 0xCC, from the record
	CMissionMember * firstMember; // 0xD0
	CMissionComponent * walker;        // 0xD4, the machine of its walk
	CAttackMachine * attack;                   // 0xD8, the machine of its attack
	DWORD     unused_0xDC;       // 0xDC
	CMissionObject * chainPrev; // 0xE0
	CMissionObject * chainNext; // 0xE4
	int       (__cdecl * playEventSound)(int event, D3DVECTOR * position); // 0xE8, the sound for an event

	CMissionObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CMissionObject();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	BOOL IsPlayerInRegion();
	BOOL IsInRange(float distance);         // always TRUE
	BOOL StartRoute();
	int  UpdateRoute();
	void CountDefeated(int count);
	int  PlayEventSound(int event, D3DVECTOR * position);
	void StopSoundHandle(int * handle);
	BOOL IsSoundHandlePlaying(int handle);
	void MoveSoundHandle(int sound, D3DVECTOR * position);
	BOOL IsInQuadRegion(D3DVECTOR * point);
	BOOL IsInSectorRegion(D3DVECTOR * point);
	BOOL IsInCircleRegion(D3DVECTOR * point);
	RouteStep * MakeStepRing(int count);
	BOOL IntersectLines(D3DVECTOR * out, D3DVECTOR * a, D3DVECTOR * b);
	BOOL HasCrossedRegion(D3DVECTOR * point);
	BOOL HasCrossedRegionOneWay(D3DVECTOR * point);
};

// By regionKind; the mission files have only 0, 1 and 5
typedef BOOL (CMissionObject::*RegionTest)(D3DVECTOR * point);
extern RegionTest g_regionTests[5];


// Where two lines in the XZ plane cross, each given by two points

#endif
