/* JSRF Decompilation: JSRF/Player/PlayerHits.hpp
Declarations for the CPlayer methods 0x00090640-0x00092A79: the contact
classification (FindPriorityContact), the state handlers dispatched through the
tables below, and the landing/damage handlers.

The methods are declared in CPlayer (JSRF/Player/CPlayer.hpp).
*/

#ifndef PLAYERHITS_HPP
#define PLAYERHITS_HPP

#include "PlayerCollision.hpp"
#include "../Mission/CMission.hpp" // PlayerStart
#include "../Stage/CSysTagManager.hpp" // CEffectManager
#include "../Event/PlayerCameraModes.hpp" // TurnAngle
#include "PlayerMovement.hpp" // CAttachedEffect

typedef void (CPlayer::*PlayerMethod)();
typedef int  (CPlayer::*PlayerContactMethod)(int side, int hitSpeed);
typedef void (CPlayer::*PlayerAngleMethod)(int direction);

// Tables of CPlayer methods; the first two are indexed by the result of
// FindPriorityContact (contact kind) and MoveStep / MoveAirborne
extern PlayerContactMethod g_lightHitContactMethods[12];
extern PlayerContactMethod g_heavyHitContactMethods[12];
extern PlayerAngleMethod   g_lightHitMoveResultMethods[4];
extern PlayerAngleMethod   g_heavyHitMoveResultMethods[4];
extern PlayerMethod        g_lightHitInAirHandlers[8];
extern PlayerMethod        g_lightHitOnGroundHandlers[8];
extern PlayerMethod        g_lightHitOnRailHandlers[8];
extern PlayerMethod        g_lightHitOnWallHandlers[8];
extern PlayerMethod        g_heavyHitInAirHandlers[8];
extern PlayerMethod        g_heavyHitOnGroundHandlers[8];
extern PlayerMethod        g_heavyHitOnRailHandlers[8];
extern PlayerMethod        g_heavyHitOnWallHandlers[8];

// Kinds of contact (ColliderResult::type) FindPriorityContact looks for, in order
extern UINT g_contactTypeOrder[8];


// The handler tables of GroundPlayerContact and its relatives: 42 tables of 12
// handlers, 0x20DC3C-0x20E41B, one per contact and speed class, indexed by the
// side of the contact. They are separate arrays: each starts 4 bytes off an
// 8-byte boundary, where an array of two or more of them would be aligned. Some
// are read for the result of the handler, so the type returns int.
typedef int (CPlayer::*PlayerIntMethod)();
extern PlayerIntMethod g_groundPlayerFastHardHandlers[12], g_groundPlayerFastMidHandlers[12], g_groundPlayerFastSoftHandlers[12], g_groundPlayerMidHardHandlers[12];
extern PlayerIntMethod g_groundPlayerMidMidHandlers[12], g_groundPlayerMidSoftHandlers[12], g_groundPlayerSlowHardHandlers[12], g_groundPlayerSlowMidHandlers[12];
extern PlayerIntMethod g_groundPlayerSlowSoftHandlers[12], g_airPlayerFastHardHandlers[12], g_airPlayerFastMidHandlers[12], g_airPlayerFastSoftHandlers[12];
extern PlayerIntMethod g_airPlayerMidHardHandlers[12], g_airPlayerMidMidHandlers[12], g_airPlayerMidSoftHandlers[12], g_airPlayerSlowHardHandlers[12];
extern PlayerIntMethod g_airPlayerSlowMidHandlers[12], g_airPlayerSlowSoftHandlers[12], g_grindPlayerFastHardHandlers[12], g_grindPlayerFastSoftHandlers[12];
extern PlayerIntMethod g_grindPlayerNotFastHardHandlers[12], g_grindPlayerNotFastSoftHandlers[12], g_grindRammedHandlers[12], g_slamContactHandlers[12];
extern PlayerIntMethod g_airMiscHandlers[12], g_gunContactHandlers[12], g_airGunContactHandlers[12], g_explosionContactHandlers[12];
extern PlayerIntMethod g_airExplosionHandlers[12], g_unusedGroundEnemyMidHandlers[12], g_unusedGroundEnemySoftHandlers[12], g_groundEnemyMidHandlers[12];
extern PlayerIntMethod g_groundEnemySoftHandlers[12], g_unusedAirEnemyMidHandlers[12], g_unusedAirEnemySoftHandlers[12], g_airEnemyMidHandlers[12];
extern PlayerIntMethod g_airEnemySoftHandlers[12], g_barricadeContactHandlers[12], g_airBarricadeHandlers[12], g_groundRammedHandlers[12];
extern PlayerIntMethod g_airRammedHandlers[12], g_unusedSkateContactMethods[12];

// Signed difference of two 16-bit angles (cdecl)
int AngleDiff(int a, int b);

#endif
