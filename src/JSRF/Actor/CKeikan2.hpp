/* JSRF Decompilation: JSRF/Actor/CKeikan2.hpp
Declarations for the object at 0x000E3090 (see CKeikan2.cpp): the mission
object CKeikan2 (vtable 0x001CEBA0, 0x3CC bytes), one of a squad that the
factory 0x000E32C0 makes for a mission object, derived from CPathEnemy.
*/

#ifndef CKEIKAN2_HPP
#define CKEIKAN2_HPP

#include "CPathEnemy.hpp" // CPathEnemy, EnemyModel, AnimationTable
#include "CRouteWalker.hpp" // CRouteWalker, RouteWalkerParams
#include "../Effect/CMotionTrail.hpp" // EnemyFile
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

struct CKeikan2 : CPathEnemy {
	CKeikan2(CMissionObject * lpParent, eACTID ActID, eACTFLAG Flags); // 0x000E30E0
	virtual ~CKeikan2();                                       // 0x000E32A0, scalar deleting destructor 0x000E34D0
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayKeikan2Sound(int event, D3DVECTOR * soundPosition);

// Makes the flock of a mission object
void MakeKeikan2(CMissionObject * owner);

#endif
