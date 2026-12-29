/* JSRF Decompilation: JSRF/Player/PlayerLandState.hpp
Declarations for the CPlayer methods 0x00090640-0x00092A79: the contact
classification (FindPriorityContact), the state handlers dispatched through the
tables below, and the landing/damage handlers.

The methods are declared in CPlayer (JSRF/Player/CPlayer.hpp).
*/

#ifndef PLAYERLANDSTATE_HPP
#define PLAYERLANDSTATE_HPP

#include "PlayerMethodsTwo.hpp"
#include "../Mission/CMission.hpp" // PlayerStart
#include "../Stage/CSysTagManager.hpp" // CEffectManager
#include "../Event/PlayerCameraModes.hpp" // TurnAngle
#include "PlayerMovement.hpp" // CPickupEffect

typedef void (CPlayer::*PlayerMethod)();
typedef int  (CPlayer::*PlayerContactMethod)(int animation, int hitSpeed);
typedef void (CPlayer::*PlayerAngleMethod)(int direction);

// Tables of CPlayer methods; the first two are indexed by the result of
// FindPriorityContact (contact kind) and MoveStep / MoveAirborne
extern PlayerContactMethod g_groundContactMethods[12];
extern PlayerContactMethod g_airContactMethods[12];
extern PlayerAngleMethod   g_groundTurnMethods[4];
extern PlayerAngleMethod   g_airTurnMethods[4];
extern PlayerMethod        g_groundTurn0Handlers[8];
extern PlayerMethod        g_groundTurn1Handlers[8];
extern PlayerMethod        g_groundTurn2Handlers[8];
extern PlayerMethod        g_groundTurn3Handlers[8];
extern PlayerMethod        g_airTurn0Handlers[8];
extern PlayerMethod        g_airTurn1Handlers[8];
extern PlayerMethod        g_airTurn2Handlers[8];
extern PlayerMethod        g_airTurn3Handlers[8];

// Kinds of contact (ColliderResult::type) FindPriorityContact looks for, in order
extern UINT g_contactTypeOrder[8];


// The state handler tables of DispatchDamage and its relatives: 42 tables of 12
// handlers, 0x20DC3C-0x20E41B, one per state, chosen by speed class, the table
// indexed by the argument. They are separate arrays: each starts 4 bytes off an
// 8-byte boundary, where an array of two or more of them would be aligned. Some
// are read for the result of the handler, so the type returns int.
typedef int (CPlayer::*PlayerIntMethod)();
extern PlayerIntMethod g_damageFastHardHandlers[12], g_damageFastMidHandlers[12], g_damageFastSoftHandlers[12], g_damageMidHardHandlers[12];
extern PlayerIntMethod g_damageMidMidHandlers[12], g_damageMidSoftHandlers[12], g_damageSlowHardHandlers[12], g_damageSlowMidHandlers[12];
extern PlayerIntMethod g_damageSlowSoftHandlers[12], g_contactFastHardHandlers[12], g_contactFastMidHandlers[12], g_contactFastSoftHandlers[12];
extern PlayerIntMethod g_contactMidHardHandlers[12], g_contactMidMidHandlers[12], g_contactMidSoftHandlers[12], g_contactSlowHardHandlers[12];
extern PlayerIntMethod g_contactSlowMidHandlers[12], g_contactSlowSoftHandlers[12], g_resultFastHardHandlers[12], g_resultFastSoftHandlers[12];
extern PlayerIntMethod g_resultNotFastHardHandlers[12], g_resultNotFastSoftHandlers[12], g_grindRammedHandlers[12], g_miscContactHandlers[12];
extern PlayerIntMethod g_airMiscHandlers[12], g_gunContactHandlers[12], g_airGunContactHandlers[12], g_explosionContactHandlers[12];
extern PlayerIntMethod g_airExplosionHandlers[12], g_unusedSlowCopMidHandlers[12], g_unusedSlowCopSoftHandlers[12], g_slowCopMidHandlers[12];
extern PlayerIntMethod g_slowCopSoftHandlers[12], g_unusedAirCopMidHandlers[12], g_unusedAirCopSoftHandlers[12], g_airCopMidHandlers[12];
extern PlayerIntMethod g_airCopSoftHandlers[12], g_fenceContactHandlers[12], g_airFenceHandlers[12], g_groundRammedHandlers[12];
extern PlayerIntMethod g_airRammedHandlers[12], g_unusedSkateContactHandlers[12];

// Signed difference of two 16-bit angles (cdecl)
int AngleDiff(int a, int b);

#endif
