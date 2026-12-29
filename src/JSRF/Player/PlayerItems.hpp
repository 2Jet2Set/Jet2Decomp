/* JSRF Decompilation: JSRF/Player/PlayerItems.hpp
What PlayerItems.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERITEMS_HPP
#define PLAYERITEMS_HPP

#include "PlayerCombo.hpp"
#include "../Stage/CPointRegistry.hpp" // RegisteredPoint
#include "AirborneState.hpp" // ICurve
#include "PlayerStateTables.hpp" // PlayerStateEntry and the player tables

void __cdecl UpdatePlayerWindowSprite(UINT actId, UINT point, UINT mode);

void __cdecl UseCanPowerUp(UINT ActID, int cans);

// NewAnimation makes a pose from an animation, PoseTreeAtTime poses the model at a frame, PoseTreeBlend
// blends two animations, or one with a pose, by a weight
struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);
BOOL PoseTreeAtTime(ModelMesh * root, Motion * dst, int frame, Motion * src, float time);
BOOL PoseTreeBlend(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB, float blend);
// Adds an animation on top of a pose, which is given twice, with the frame 0
void PoseTreeOverlaid(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB);
void FreeAnimation(void * ptr);


#endif
