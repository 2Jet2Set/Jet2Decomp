/* JSRF Decompilation: JSRF/Player/PlayerHelpers.hpp
What PlayerHelpers.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERHELPERS_HPP
#define PLAYERHELPERS_HPP

#include "CPlayer.hpp"
#include "../Mission/RacePathManager.hpp" // CSysRacePathManager, TrianglePlane, g_talkRegistry
#include "../Mission/TalkCharLive.hpp" // TalkCharLive, TalkCharRecord
#include "../Mission/CTalkEvent.hpp" // CTalkEvent, PlayerCamera
#include "../Mission/CMission.hpp" // PlayerStart
#include "../Mission/CPaintModel.hpp" // CLayeredModel
#include "../Mission/CGizaModel.hpp"
#include "../Stage/CSysTagManager.hpp" // CSysTagManager, TagData, CEffectManager
#include "../Hud/Timer.hpp" // PortalMember
#include "PlayerEffects.hpp" // CPlayerEffects, CWindEffect, CSkateRibbon, CWallrideRibbon
#include "../../MUSASHI/MMatrix.hpp"
#include "../Actor/CSysTeleporterManager.hpp"
#include "../Actor/CProjectile.hpp"
#include "../Effect/RibbonTrail.hpp"
#include "../Sound/TrtSoundXbox.hpp"

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern CSysTeleporterManager     g_TeleporterManager;

#include "../../MUSASHI/CollisionPlane.hpp"

// Where the player touches the stage: the plane and how deep. SweepSphere merges the corners of its triangles
// into one plane and takes the surface of the first
struct CollisionContact {
	CollisionPlane plane;      // 0x00
	float            depth;      // 0x20
	D3DVECTOR        points[20]; // 0x24
	UINT             pointCount; // 0x114
	UINT             flags;      // 0x118, eSURFACE
	UINT             attribute;  // 0x11C, of the surface
	DWORD            madeBySphere; // 1 from SweepSphere, 0 from SweepBody
};

// What SlopeAngle hands to IntersectLinePlane
struct SlopeLine {
	D3DVECTOR start;     // 0x00
	DWORD     unused_0x0C;
	D3DVECTOR direction; // 0x10
	DWORD     unused_0x1C;
};

// What CPlayer::Spray makes (vtable 0x001CD048): after 60 frames it hands the two states to the tag
struct CSprayTagTimer : CActBase {
	int   framesLeft;
	UINT  tagId;
	DWORD delayedFrontTagState; // TagData's
	DWORD delayedBackTagState; // TagData's

	CSprayTagTimer(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT tag, DWORD * values);
	virtual ~CSprayTagTimer();
	virtual void Exec0Default();
};

#include "CPlayerStandIn.hpp"

#include "../Effect/CRibbonTrail.hpp"

// For MakeRibbon
struct PlayerRibbonParam {
	D3DVECTOR position; // 0x00
	float     width;    // 0x0C
	int       maxPoints; // 30 for the player
	int       colour;   // 0x14
	void *    texFile;  // 0x18, of the texture
	float     alongStart;
	float     acrossFirst;
	float     alongEnd;
	float     acrossSecond;
};

// Draws the sprite of a point (made by CPlayer::CPlayer)
struct CPointSprite : CActBase {
	int point; // 0x44, in g_pointRegistry
	CPointSprite(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int point);
	virtual ~CPointSprite();

	virtual void DrawListDefault(unsigned phase);
};

// By MovementState, for Exec0Default; NULL for nothing
typedef void (CPlayer::*MovementStateFunc)();
extern MovementStateFunc g_movementFrameMethods[28];

// By MovementState, for Exec1Default
extern MovementStateFunc g_movementStateMethods[28];
// The bones of CPlayer::holdPositions
extern UINT g_holdBoneIndices[3];

#include "../Mission/MissionWindowInterface.hpp"   // SetWindowExitName, SetWindowItemRoulette
#include "../Menu/CPauseScreen.hpp"   // SetPauseMenuFlag
// Of the current matrix
void MatrixAngles(int * angles);

#include "CCarriedBall.hpp"
#include "../Actor/CSysTeleporterManager.hpp"

extern ColliderCylinder g_PlayerColliderCylinderTemplate;
extern PlayerParams g_playerParams;

#endif
