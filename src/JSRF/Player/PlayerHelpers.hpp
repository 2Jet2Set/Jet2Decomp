/* JSRF Decompilation: JSRF/Player/PlayerHelpers.hpp
What PlayerHelpers.cpp needs; the methods are in CPlayer.hpp.
*/

#ifndef PLAYERHELPERS_HPP
#define PLAYERHELPERS_HPP

#include "CPlayer.hpp"
#include "../Mission/RacePathManager.hpp" // CSysRacePathManager, TrianglePlane, g_talkRegistry
#include "../Mission/TalkCharLive.hpp" // TalkCharLive, TalkCharRecord, MatrixAngles
#include "../Mission/CTalkEvent.hpp" // CTalkEvent, PlayerCamera
#include "../Mission/CMission.hpp" // PlayerStart
#include "../Mission/CPaintModel.hpp" // CLayeredModel
#include "../Mission/CGizaModel.hpp"
#include "../Stage/CSysTagManager.hpp" // CSysTagManager, TagData, CEffectManager
#include "../Hud/Timer.hpp" // PortalMember
#include "PlayerEffects.hpp" // CPlayerEffects, CWindEffect, CSkateRibbon, CWallrideRibbon
#include "../../MUSASHI/MMatrix.hpp"
#include "../Actor/CSysTeleporterManager.hpp"

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern CSysPortalManager         g_PortalManager;
extern CSysTeleporterManager     g_TeleporterManager;
extern CSysPlaneRegionManager    g_PlaneRegionManager;
extern CSysBoxRegionManager      g_BoxRegionManager;
extern CSysExitNameRegionManager g_ExitNameRegionManager;
extern CSysCameraRegionManager   g_CameraRegionManager;
extern CSysDeathWarpManager      g_DeathWarpManager;
extern CSysChallengeRegionManager g_ChallengeRegionManager;
extern CSysRouteSectionManager           g_routeSectionManager;
extern CPointRegistry           g_pointRegistry;
extern CSysTagManager            g_lpTagManager;

void  __fastcall vSum(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vVecProd(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vDiff(D3DVECTOR * out, D3DVECTOR * u, D3DVECTOR * v);
float __fastcall vNorm(D3DVECTOR * v);
float __fastcall vNormalizedEx(D3DVECTOR * out, D3DVECTOR * v);
float __fastcall vDot(D3DVECTOR * u, D3DVECTOR * v);
float __fastcall Sin(int x);
float __fastcall Cos(int x);
float __cdecl    FSqrt(float x);

// From one angle to the other, the short way
int AngleDiff(int a, int b);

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

#include "../../MUSASHI/CollisionPlane.hpp"
float __cdecl IntersectPlanes(float * out, float * planeA, float * planeB);

// What SlopeAngle hands to IntersectLinePlane
struct SlopeLine {
	D3DVECTOR start;     // 0x00
	DWORD     unused_0x0C;
	D3DVECTOR direction; // 0x10
	DWORD     unused_0x1C;
};

// The window of the player
void __cdecl SetWindowParts(UINT ActID, UINT parts, int show);
void __cdecl UpdateWindowSprite(UINT ActID, UINT key, D3DVECTOR * point, UINT operation);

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
void MakeRibbon(CActBase * lpParent, eACTID ActID, struct TrailParam * param);

// Draws the sprite of a point (made by CPlayer::CPlayer)
struct CPointSprite : CActBase {
	int point; // 0x44, in g_pointRegistry
	CPointSprite(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int point);
	virtual ~CPointSprite();

	virtual void DrawListDefault(unsigned phase);
};

UINT getMissionFlags5Inverted();

void __fastcall vAdd(D3DVECTOR * u, D3DVECTOR * v);

// By the handle of a sound
BOOL IsSoundPlaying(int handle);
BOOL StopSound(int handle);
BOOL SetSoundPosition3D(int handle, D3DVECTOR * position);

// By MovementState, for Exec0Default; NULL for nothing
typedef void (CPlayer::*MovementStateFunc)();
extern MovementStateFunc g_movementFrameMethods[28];

// By MovementState, for Exec1Default
extern MovementStateFunc g_movementStateMethods[28];
// The bones of CPlayer::holdPositions
extern UINT g_holdBoneIndices[3];

#include "../Mission/MissionWindowInterface.hpp"   // SetWindowExitName, SetWindowItemRoulette
#include "../Menu/CPauseScreen.hpp"   // SetPauseMenuFlag
void ThrowProjectile(D3DVECTOR * position, D3DVECTOR * direction, int target, int type);

#include "CCarriedBall.hpp"
#include "../Actor/CSysTeleporterManager.hpp"

extern ColliderCylinder g_PlayerColliderCylinderTemplate;
extern PlayerParams g_playerParams;

#endif
