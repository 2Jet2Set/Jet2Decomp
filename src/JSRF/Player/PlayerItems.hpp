/* JSRF Decompilation: JSRF/Player/PlayerItems.hpp
What PlayerItems.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERITEMS_HPP
#define PLAYERITEMS_HPP

#include "PlayerCombo.hpp"
#include "../Stage/CPointRegistry.hpp" // RegisteredPoint
#include "AirborneState.hpp" // ICurve
#include "PlayerStateTables.hpp" // PlayerStateEntry and the player tables

// Marks a point as drawn (mode 0 to 3) for the action that is drawing
void __cdecl UpdatePlayerWindowSprite(UINT actId, UINT point, UINT mode);

// Sets the effect of a sprite file (cdecl)
void __cdecl UseCanPowerUp(UINT ActID, int cans);

// Animation functions of the player (cdecl): NewAnimation makes a pose from an
// animation, PoseTreeAtTime poses the model with one animation at a frame,
// PoseTreeBlend blends two animations (or an animation into a pose) by a weight
struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);
BOOL PoseTreeAtTime(ModelMesh * root, Motion * dst, int frame, Motion * src, float time);
BOOL PoseTreeBlend(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB, float blend);
// PoseTreeOverlaid adds an animation at a time on top of a pose (the pose twice, the frame 0 twice)
void PoseTreeOverlaid(ModelMesh * root, Motion * dst, int frame, Motion * a, float timeA, Motion * b, float timeB);
void FreeAnimation(void * ptr);


#endif
