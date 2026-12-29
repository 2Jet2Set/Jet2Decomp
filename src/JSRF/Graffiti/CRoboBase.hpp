/* JSRF Decompilation: JSRF/Graffiti/CRoboBase.hpp
Declarations for the object at 0x000EB750 (see CRoboBase.cpp): the sound
callback of the component CRobo and the methods of its helper
CRoboBase (declared in CRobo.hpp), with the data they read.
*/

#ifndef CROBOBASE_HPP
#define CROBOBASE_HPP

#include "CRobo.hpp" // CRoboBase, PlayRoboSound
#include "../Stage/CSysTagManager.hpp" // TagData, g_lpTagManager
#include "../Actor/CArmKaijin.hpp"
#include "../Player/PlayerMethodsTwo.hpp" // ObjectGrindPathNode
#include "../Mission/CPaintProgress.hpp" // the model of the helper

// Tag records of the four marks (kind 0 uses all four, kind 1 the first three)
extern TagData     g_roboTagMiddle;
extern TagData     g_roboTagPosX;
extern TagData     g_roboTagNegX;
extern TagData     g_roboTagBottom;
// By collider list: the points, the normals and the nodes of the model that carry them
extern D3DVECTOR * g_roboRailPointLists[6];
extern D3DVECTOR * g_roboRailNormalLists[6];
extern int *       g_roboRailMeshLists[6];
// The total of the paint that sets the flag 0x10000 of the owner, by kind
extern float       g_roboPaintNeeded[2];
// The entries of the pose that the paint of each of the four sprays sets
extern int         g_roboPoseSlots[4];

#endif
