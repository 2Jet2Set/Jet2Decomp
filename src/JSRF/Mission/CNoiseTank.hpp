/* JSRF Decompilation: JSRF/Mission/CNoiseTank.hpp
Declarations for the object at 0x000E7670 (see CNoiseTank.cpp): the mission
object CNoiseTank (vtable 0x001CEDF0, second vtable 0x001CEDE8 at 0x44,
0x104 bytes), a member of a group that the factory 0x000E7D70 makes for a
mission object, and the machine of the group (CNoiseTankDrawer).
*/

#ifndef CNOISETANK_HPP
#define CNOISETANK_HPP

#include "../Actor/CPathEnemy.hpp" // EnemyModel, Progress, AddManagerPoint
#include "../Effect/CMotionTrail.hpp" // EnemyFile
#include "../Actor/CRouteWalker.hpp" // CMissionComponent
#include "../Stage/CFadingModel.hpp" // SpawnFadingModel
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Stage/CSysTagManager.hpp" // CEffectManager
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

// What the group reads of the entry of a member in the record of the mission
// object (0x1C bytes): where it starts, how it faces and a word whose bit 0
// picks the animation
struct NoiseTankRecord {
	D3DVECTOR  position;   // 0x00
	Angles angles;     // 0x0C
	UINT       flags;      // 0x18
};
struct NoiseTankRecords {
	BYTE                 pad_0x00[0x0C];
	UINT                 count;     // 0x0C
	NoiseTankRecord * records;   // 0x10
};

// The file FileGet(eFILETYPE_ENEMY, eENEMY_NOISETANK, 0, 0) returns
struct NoiseTankFile {
	Progress * *  models;       // 0x00
	BYTE          pad_0x04[0x14];
	Motion * *     animations;   // 0x18, two
};

struct CNoiseTank : CActBase, CMissionMember {
	int                 state;      // 0xBC, index of the state function in g_noiseTankStates
	int                 counter;    // 0xC0
	UINT                index;      // 0xC4, of the objective that the member stands for
	EnemyModel * model;      // 0xC8
	Progress *          shadowModel;        // 0xCC
	Motion *             animation;  // 0xD0
	float               frame;      // 0xD4, a random start
	ColliderSphereQuery body;       // 0xD8
	int                 pointId;    // 0xFC
	int                 releasePoint;        // 0x100

	CNoiseTank(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, NoiseTankRecord * record, UINT index);   // 0x000E7A60
	virtual ~CNoiseTank();                                       // 0x000E76F0, scalar deleting destructor 0x000E7C80
	virtual void Exec0Default();                                   // 0x000E7770
	virtual void Exec1Default();                                   // 0x000E7CA0

	void DrawMember();
	void WaitForPlayer();
	void Vanish();
	void WaitToDelete();
	void DeleteMember();
	void LoopIdle();
};

// The state functions of the members, by state number (filled at start-up)
typedef void (CNoiseTank::*NoiseTankState)();
extern NoiseTankState g_noiseTankStates[];

// The machine of the group (vtable 0x001CEE30, 0x30 bytes): draws the members
struct CNoiseTankDrawer : CMissionComponent {
	CMissionObject * owner; // 0x04
	BYTE           pad_0x08[0x28];

	virtual void Update() {}
	virtual void LateUpdate() {}
	virtual void Draw(unsigned phase);                 // 0x000E7A00
	virtual void DrawFreezeCam(unsigned phase);                   // inline, folded into 0x000AEE80
	// No destructor of its own: the compiler's is 0x000E7EB0, the scalar deleting destructor is folded into 0x000CD890
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayNoiseTankSound(int eventId, D3DVECTOR * position);

// Makes the group of a mission object
void __cdecl MakeNoiseTank(CMissionObject * owner, NoiseTankRecords * record);

#endif
