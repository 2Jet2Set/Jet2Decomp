/* JSRF Decompilation: JSRF/Stage/CTower.hpp
Declarations for the object at 0x000F08E0 (see CTower.cpp): the action
CTower (vtable 0x001CEFE8, 0x78 bytes), a model with two effects that
plays two animations and is drawn with the parts of its model posed.
*/

#ifndef CTOWER_HPP
#define CTOWER_HPP

#include "../Actor/CSquadEnemy.hpp" // EnemyModel, AnimationTable, CEffectManager, Angles
#include "../Graffiti/RoboBomb.hpp" // RotateCoord
#include "../Event/Action.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "CBarricade.hpp" // PlacementRecord, PlacementList

// What the action reads of the file FileGet(eFILETYPE_ENEMY, eENEMY_TOWER, 0, 0)
// returns: the models at 0x00 and the table of the animations at 0x18
struct TowerFile {
	EnemyModel * *  models;       // 0x00
	BYTE                   pad_0x04[0x14];
	AnimationTable *         animations;   // 0x18
};

struct CTower : CActBase {
	D3DVECTOR               position;    // 0x44
	Angles              angles;      // 0x50
	EnemyModel * *   models;      // 0x5C
	float                   light;       // 0x60, from LightStack::LightValue
	AnimationTable *          animations;  // 0x64
	float                   frames[2];   // 0x68
	int                     effects[2];  // 0x70, handles of CEffectManager::CreateEffect

	CTower(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, PlacementRecord * record);   // 0x000F08E0
	virtual ~CTower();                                // 0x000F0A40, scalar deleting destructor 0x000F0CD0
	virtual void Exec0Default();                            // 0x000F0AC0
	virtual void DrawListDefault(unsigned phase);         // 0x000F0B00
	virtual void DrawListFreezeCam(unsigned phase);       // inline, folded into 0x000B3DE0
	virtual void DrawListUncoveredPause(unsigned phase);  // inline, folded into 0x000B3DE0
};

#endif
