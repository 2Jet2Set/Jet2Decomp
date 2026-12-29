/* JSRF Decompilation: JSRF/Event/PlayerCameraModes.hpp
What the modes of PlayerCamera share, and the routes of the computer players for CPlayerInput.
*/

#ifndef PLAYERCAMERAMODES_HPP
#define PLAYERCAMERAMODES_HPP

#include <math.h>
#include "../Player/PlayerHelpers.hpp"
#include "../Hud/ScreenVertex.hpp"
#include "../../MUSASHI/MMatrix.hpp"

// Move an angle or a number towards the target by step at most
int   TurnAngle(int angle, int target, int step);
float Approach(float value, float target, float step);

float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);
void  __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);
float __fastcall DistanceXZ(float * from, float * to);
float __cdecl    fmin(float a, float b);
float __cdecl    fmax(float a, float b);

eACTID MakeWindow(CActBase * parent);
void __cdecl SetWindowPartFlags(UINT ActID, UINT mask, int on);

// The offsets of the eye and the target from the player, and the fields of view
extern D3DVECTOR g_wallrideEyeOffset;
extern UINT      g_wallrideFov;
extern UINT      g_cameraFov;
extern D3DVECTOR g_grindEyeOffset;
extern D3DVECTOR g_verticalGrindEyeOffset;
extern D3DVECTOR g_verticalGrindTargetOffset;
extern D3DVECTOR g_playerTargetOffset;
extern D3DVECTOR g_lockOnOffsets[2];
extern D3DVECTOR g_graffitiOffsets[2];
extern D3DVECTOR g_halfpipeAirEyeOffset;
extern D3DVECTOR g_halfpipeAirTargetOffset;
extern D3DVECTOR g_handplantEyeOffset;
extern D3DVECTOR g_handplantTargetOffset;

// A corner of the quad that shows the boost
struct BoostQuadVertex {
	float x;
	float y;
	float z;
	float u0;
	float v0;
	float u1;
	float v1;
};
extern BoostQuadVertex g_boostQuadVertices[4];
extern WORD             g_boostQuadIndices[6];

// The part of the screen by the number of players and the player
extern D3DRECT g_viewportsByPlayerCount[5][4];

// What a mode does when it is entered, in Exec0Default and in Exec1Default
typedef void (PlayerCamera::*PlayerCameraModeFunc)();
extern PlayerCameraModeFunc g_modeEnterFunctions[15];
extern PlayerCameraModeFunc g_modeExec0Functions[15];
extern PlayerCameraModeFunc cameraModeFunctions[15];

// What a computer player does at a node of its way
enum ePATHNODE {
	ePATHNODE_GO,
	ePATHNODE_JUMP,
	ePATHNODE_END,
	ePATHNODE_BOOST
};

// The way of a computer player: a list of entries, each a condition (a graph) or a target. A target is a set
// of graphs and what it wants to reach.
struct PathNode {
	BYTE      pad_0x00[0x90]; // the volume of the node
	D3DVECTOR position;       // 0x90
	UINT      kind;           // 0x9C, ePATHNODE
	BYTE      pad_0xA0[0xAC - 0xA0];
	float     stickMagnitude; // 0xAC, 0 to 1
	UINT      flags;          // 0xB0, ePATHNODEFLAG
	int       * sectionIndices; // 0xB4, that must be open
	UINT      sectionCount;   // 0xB8
	UINT *    neighbours;     // 0xBC
	UINT      neighbourCount; // 0xC0
	BYTE      pad_0xC4[0xD0 - 0xC4];
};
struct PathGraph {
	UINT           condition;      // 0x00, for IsConditionMet
	int            conditionValue; // 0x04
	BYTE           pad_0x08[0x10 - 0x08];
	PathNode *     nodes;          // 0x10
	UINT           nodeCount;      // 0x14
	int            * sectionIndices; // 0x18, that must be open
	UINT           sectionCount;   // 0x1C
};
struct RouteTarget {
	enum {
		GOAL_BALL,    // where it lies or waits
		GOAL_CARRIER, // the player of another team who has the ball
		GOAL_OPPONENT // any player of another team
	};

	UINT        goalKind;   // 0x00, GOAL_
	PathGraph * graphs;     // 0x04
	UINT        graphCount; // 0x08
};
struct RouteEntry {
	enum {
		ENTRY_GRAPH, // a PathGraph, followed while its condition is met
		ENTRY_TARGET // a RouteTarget
	};

	UINT   type;      // 0x00, ENTRY_
	void * content;   // 0x04
};
struct Route {
	RouteEntry * entries;      // 0x00
	UINT         entryCount;   // 0x04
	struct SectionSource * sections; // 0x08, for g_routeSectionManager.AddSectionRegion
	UINT         sectionCount; // 0x0C
};

#include "../Actor/TeleporterMember.hpp"

int  FlagsTaken();
extern UINT g_padIndices[8];
int  xyToAngle(float x, float y);
UINT Random();

#endif
