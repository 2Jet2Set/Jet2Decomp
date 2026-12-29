/* JSRF Decompilation: JSRF/Actor/CMissionObject.hpp
Declarations for the object at 0x000C5830 (see CMissionObject.cpp): the mission
object CMissionObject (vtable 0x001CDFF0) and its member
(CMissionMember, vtable 0x001CE1B8). Moved here from MissionObjectManager.hpp,
which includes this file.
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

// The flags of a mission object. The bits from 24 to 30 belong to the kinds, which name their own.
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
	eMEMBERFLAG_ONOBJECT   = 1 << 28, // not on the stage
	eMEMBERFLAG_CALLEDBACK = 1 << 31  // to its place
};

// A member of a mission object (vtable 0x001CE1B8, 0x78 bytes). Offsets are from the start of the member. Slot 0 links it to its owner, slot 1 unlinks it; derived classes (0x001CE1C0, 0x001CE1C8, where it
// sits at offset 0x44 of the object) override the second.
struct CMissionMember {
	D3DVECTOR     position;        // 0x04
	Angles    angles;          // 0x10
	float         speed;           // 0x1C
	float         fall;            // 0x20, added to the height every frame
	D3DVECTOR     aimPoint;                  // 0x24
	float         distance;        // 0x30, to the player
	D3DVECTOR4    sphere;        // 0x34, the centre and radius of the model's bounding sphere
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

	virtual void AddToOwner(CMissionMember * prev, CMissionObject * owner, DWORD index); // makes the member the first or the next of the list
	virtual void RemoveFromOwner();                                                  // takes the member out of the list
};

// The mission object (vtable 0x001CDFF0, 0xEC bytes); only the fields that the
// functions of this object use are named
struct RouteStep;

struct CMissionObject : CActBase {
	D3DVECTOR position;       // 0x44, the place of the object; it starts at home (0x80)
	Angles    angles;       // 0x50, the heading (three angles); it starts at homeAngles (0x8C)
	float     speed;       // 0x5C, the speed along the heading
	float     verticalSpeed;       // 0x60, the vertical speed (falls when negative)
	int       startNode;       // 0x64, the node of the graph that the route starts in
	DWORD     timer;       // 0x68, a frame counter of the states
	int       attacksLeft;       // 0x6C, the attacks that may still be ordered
	float     playerDistance;       // 0x70, the distance to the player
	D3DVECTOR movement;       // 0x74, the movement of the frame
	D3DVECTOR home;       // 0x80, the place the object was made at
	Angles    homeAngles;       // 0x8C, the heading the object was made with
	int       memberCount;       // 0x98, a count taken from the record, at most 5 for the default kind
	UINT      kind;           // 0x9C, the record's kind
	int       regionKind;       // 0xA0, the index of the test of the region in g_regionTests
	UINT      flags;          // 0xA4, eOBJECTFLAG
	D3DVECTOR * target;     // 0xA8, the point the walk goes toward (the player, or the follow point of the object before)
	D3DVECTOR followPoint;   // 0xAC, where the object after this one in the chain follows
	int       targetNode;       // 0xB8, -1; the node of the graph that the route ends in
	RouteStep * route;       // 0xBC, the route (a ring of RouteStep made by MakeStepRing)
	DWORD     unused_0xC0;
	RouteStep * routeBuffer;       // 0xC4, the same ring (freed by the destructor)
	D3DVECTOR * formation;     // 0xC8, the places of the members (a table of vectors)
	MissionRegion * region;       // 0xCC, the record's third word; the region for the tests
	CMissionMember * firstMember; // 0xD0, the first of its members
	CMissionComponent * walker;        // 0xD4, the walk of the object (its state machine)
	CAttackMachine * attack;                   // 0xD8, the state machine of the attack, which keeps the current member
	DWORD     unused_0xDC;       // 0xDC
	CMissionObject * chainPrev; // 0xE0, the object before this one in a chain
	CMissionObject * chainNext; // 0xE4, the object after
	int       (__cdecl * callback)(int event, D3DVECTOR * position); // 0xE8, the sound and event callback of the kind

	CMissionObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CMissionObject();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	BOOL IsPlayerInRegion();
	BOOL IsInRange(float distance);         // returns TRUE
	BOOL StartRoute();
	int  UpdateRoute();
	void CountDefeated(int count);
	int  RunCallback(int event, D3DVECTOR * position);
	void StopSoundHandle(int * handle);
	BOOL IsSoundHandlePlaying(int handle);
	void MoveSoundHandle(int sound, D3DVECTOR * position);
	BOOL IsInQuadRegion(D3DVECTOR * point);
	BOOL IsInSectorRegion(D3DVECTOR * point);
	BOOL IsInCircleRegion(D3DVECTOR * point);
	RouteStep * MakeStepRing(int count);
	BOOL IntersectLines(D3DVECTOR * out, float * a, float * b);
	BOOL HasCrossedRegion(D3DVECTOR * point);
	BOOL HasCrossedRegionOneWay(D3DVECTOR * point);
};

// The tests of the region of an object by the index in regionKind
typedef BOOL (CMissionObject::*RegionTest)(D3DVECTOR * point);
extern RegionTest g_regionTests[5];


// The crossing of two lines in the XZ plane, each given by two points (6 floats)

#endif
