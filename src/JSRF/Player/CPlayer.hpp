/* JSRF Decompilation: JSRF/Player/CPlayer.hpp
CPlayer, the player, with its input (CPlayerInput), the states, contacts and items it knows, and the classes
of Pickups.cpp.
*/

#ifndef CPLAYER_HPP
#define CPLAYER_HPP

#include "../Event/Action.hpp"
#include "../../MUSASHI/CollisionPlane.hpp"
#include "Motion.hpp"
#include "../Files/SaveData.hpp" // eFLAGLIST
#include "../Files/PlayerFile.hpp"
#include "../Effect/CLensFlare.hpp" // CollisionQuery
#include <xtl.h>
#include "../Files/CResourceManager.hpp"
#include "../Event/CSysCameraRegionManager.hpp"
#include "../Stage/CSysDeathWarpManager.hpp"
#include "../Stage/ExitNameRegionManager.hpp"
#include "../Stage/PlaneRegionManager.hpp"
#include "../Stage/CSysTagManager.hpp"
#include "../Stage/CPointRegistry.hpp"
#include "../Mission/RacePathManager.hpp"
struct TeleporterMember;
struct CameraAnim;
struct SectionRegion;
struct ChallengeMember;

struct ComboList;
struct GrindPath;
struct ObjectGrindPathNode;

extern ColliderSphere g_colliderSphereTemplatePickup;

// What a mission's file holds
struct MissionBinPickup {
	D3DVECTOR position;
	DWORD     type; // ePICKUP
};
struct MissionBinPickupList {
	MissionBinPickup * pickups;
	UINT               count;
};

struct GraffitiSoul {
	D3DVECTOR position;
	UINT      soulId;
	D3DVECTOR appearCameraPos1;
	DWORD     unused_0x1C;
	D3DVECTOR appearCameraPos2;
	DWORD     unused_0x2C;
};

// Where a mystery tape lies, and its flag in eFLAGLIST_RIDDLETAPE, set once it is collected
struct MysteryTapePlacement {
	D3DVECTOR position;
	DWORD     flagIndex;
};

// For CPickupList, of the misc file
extern CModel * g_miscFile1Pointers[18];
extern Motion * g_miscFile4Pointers[9];

enum ePICKUP {
	ePICKUP_YELLOWCAN,  // one can
	ePICKUP_BLUECAN,    // five cans
	ePICKUP_REDCAN,     // stamina
	ePICKUP_REDCAN2,    // the same
	ePICKUP_UNUSED,     // gives nothing, and no mission has one
	ePICKUP_VSITEM
};

// The models of a player's file: the body, and what is drawn on it for the face and the hands
enum ePLAYERMODEL {
	ePLAYERMODEL_BODY,
	ePLAYERMODEL_FACE,
	ePLAYERMODEL_FACESHUTEYES,
	ePLAYERMODEL_FACESMILE,
	ePLAYERMODEL_FACEGRIMACE,
	ePLAYERMODEL_LEFTHAND,
	ePLAYERMODEL_LEFTHANDOPEN,
	ePLAYERMODEL_LEFTHANDFIST,
	ePLAYERMODEL_RIGHTHAND     = 9, // no file has a model 8
	ePLAYERMODEL_RIGHTHANDOPEN,
	ePLAYERMODEL_RIGHTHANDFIST,
	ePLAYERMODEL_RIGHTHANDCAN       // with a spray can
};

// The side from which something hits the player (ContactSide): the entry of the tables of contact handlers
enum eHITSIDE {
	eHITSIDE_FRONT,             // the two move against each other
	eHITSIDE_FRONTLEFT,
	eHITSIDE_FRONTRIGHT,
	eHITSIDE_FRONTSAMEWAY,      // they move the same way
	eHITSIDE_FRONTLEFTSAMEWAY,
	eHITSIDE_FRONTRIGHTSAMEWAY,
	eHITSIDE_REAR,
	eHITSIDE_REARLEFT,
	eHITSIDE_REARRIGHT,
	eHITSIDE_REARSAMEWAY,
	eHITSIDE_REARLEFTSAMEWAY,
	eHITSIDE_REARRIGHTSAMEWAY
};

// The player's last trick, by its button (CPlayer::trickType)
enum eTRICK {
	eTRICK_NONE,
	eTRICK_START, // the jump, or the landing on a rail
	eTRICK_X,
	eTRICK_Y      // it takes the higher multipliers
};

// Where the target of a throw is, as the player skates
enum eTHROW {
	eTHROW_AHEAD,
	eTHROW_AHEADLEFT,
	eTHROW_AHEADRIGHT,
	eTHROW_LEFT,
	eTHROW_RIGHT,
	eTHROW_BEHINDLEFT,
	eTHROW_BEHINDRIGHT,
	eTHROW_BEHIND
};

// What the player throws (ThrowProjectile)
enum ePROJECTILE {
	ePROJECTILE_MINE,
	ePROJECTILE_HOMING, // flies to a player; without one it falls
	ePROJECTILE_FALLING
};

// The part of the player's sphere collider that a contact names: the low byte of its subtype
enum ePLAYERPART {
	ePLAYERPART_FRONT = 1,
	ePLAYERPART_REAR,
	ePLAYERPART_LEFT,
	ePLAYERPART_RIGHT
};

// Where the player bumps into an enemy or another player: the parts that the contacts name, put together
enum ePLAYERBUMP {
	ePLAYERBUMP_NONE,
	ePLAYERBUMP_FRONTORREAR,
	ePLAYERBUMP_FRONTLEFT,
	ePLAYERBUMP_FRONTRIGHT,
	ePLAYERBUMP_LEFT,
	ePLAYERBUMP_RIGHT,
	ePLAYERBUMP_REARLEFT,
	ePLAYERBUMP_REARRIGHT
};

// And the second byte, which says what a contact with the player does
enum ePLAYERCONDITION {
	ePLAYERCONDITION_NORMAL,
	ePLAYERCONDITION_TALKING,
	ePLAYERCONDITION_INVINCIBLE,
	ePLAYERCONDITION_BOOSTING
};

// Where a move of the player ends
enum ePLAYERMOVE {
	ePLAYERMOVE_AIR,
	ePLAYERMOVE_GROUND,
	ePLAYERMOVE_RAIL,
	ePLAYERMOVE_WALL
};

// Which way the walls pushed the player out in a step, as the player faces. Faster than 1.3888888 it is only
// back or forward. The tables of methods under each ePLAYERMOVE are indexed by it
enum ePLAYERPUSH {
	ePLAYERPUSH_NONE,
	ePLAYERPUSH_BACK         = 2,
	ePLAYERPUSH_BACK_FAST,
	ePLAYERPUSH_RIGHT,
	ePLAYERPUSH_LEFT,
	ePLAYERPUSH_FORWARD,
	ePLAYERPUSH_FORWARD_FAST
};

// What FindPriorityContact finds
enum ePLAYERCONTACT {
	ePLAYERCONTACT_NONE,
	ePLAYERCONTACT_PLAYER,
	ePLAYERCONTACT_ENEMY     = 3,
	ePLAYERCONTACT_SLAM,
	ePLAYERCONTACT_BARRICADE,
	ePLAYERCONTACT_EXPLOSION,
	ePLAYERCONTACT_FIRE,
	ePLAYERCONTACT_SHOT,
	ePLAYERCONTACT_RAMS,          // boosts into another player
	ePLAYERCONTACT_RAMMED,        // another player boosts into this one
	ePLAYERCONTACT_TRAIN          // or the foot of CArmKaijin
};

// The points of the player's model that others follow (attachPoints)
enum ePLAYERPOINT {
	ePLAYERPOINT_FOOT0,
	ePLAYERPOINT_FOOT1,
	ePLAYERPOINT_BUBBLE,
	ePLAYERPOINT_BOOST0  = 5,
	ePLAYERPOINT_BOOST1,
	ePLAYERPOINT_BODY    = 11,
	ePLAYERPOINT_THROW,
	ePLAYERPOINT_RIBBONA = 15,
	ePLAYERPOINT_RIBBONB = 17,
	ePLAYERPOINT_BALL    = 19  // carried
};

// The voice of the player for a hit, in DealDamage
enum eHITVOICE {
	eHITVOICE_NONE = -1,
	eHITVOICE_FLINCH,     // and a shot
	eHITVOICE_HURT,
	eHITVOICE_SLAM,       // an explosion and a barricade too
	eHITVOICE_CRASH,      // a landing that hurts
	eHITVOICE_BURN
};

// What DealDamage shows of a hit
enum eHITEFFECT {
	eHITEFFECT_NONE,
	eHITEFFECT_RAM,
	eHITEFFECT_SLAM,      // and a fall
	eHITEFFECT_FIRE,
	eHITEFFECT_BARRICADE,
	eHITEFFECT_SHOT,      // and an explosion
	eHITEFFECT_TIREDRAM
};

// A pickup of CPickupList. Position and type come from the mission's file
struct Pickup {
	D3DVECTOR           position;
	DWORD               type;      // 0x0C, ePICKUP
	int                 regionHandle;
	DWORD               hideFrames;  // the frames until it comes back
	BOOL                visible;  // always TRUE; it is drawn while this is set
	BOOL                drawn;  // its model was drawn in this frame
	float               model0Frame;
	float               model1Frame;
	float               scale;  // grows from 0.05 to 1
	float               light;
	ColliderSphereQuery query;     // 0x30
};

// The buttons of a player (CPlayerInput::buttonMask), from the pad, a recording or the route of a computer player. A
// record holds the first six; the ones from bit 16 on are set in the frame the button goes down.
enum ePLAYERBUTTON {
	ePLAYERBUTTON_JUMP          = 1 <<  0, // A
	ePLAYERBUTTON_BOOST         = 1 <<  1, // B, also uses the item held
	ePLAYERBUTTON_SPRAY         = 1 <<  2, // the right trigger, also talks
	ePLAYERBUTTON_YTRICK        = 1 <<  3,
	ePLAYERBUTTON_XTRICK        = 1 <<  4,
	ePLAYERBUTTON_SLIDE         = 1 <<  5, // the left stick pressed
	ePLAYERBUTTON_JUMPPRESSED   = 1 << 16,
	ePLAYERBUTTON_BOOSTPRESSED  = 1 << 17,
	ePLAYERBUTTON_SPRAYPRESSED  = 1 << 18,
	ePLAYERBUTTON_YTRICKPRESSED = 1 << 19,
	ePLAYERBUTTON_XTRICKPRESSED = 1 << 20,
	ePLAYERBUTTON_SLIDEPRESSED  = 1 << 21,
	ePLAYERBUTTON_CAMERAPRESSED = 1 << 22  // the left trigger: the camera goes behind the player or locks on
};

// The input of one frame or of several in a row, as CPlayerInput records and replays it
struct InputRecord {
	WORD frames;         // 0x00, how long it lasts; bit 15 marks the last one
	WORD stickMagnitude; // 0x02, 65535 for the full way
	WORD buttons;        // 0x04
	WORD stickAngle;     // 0x06
};

// What drives a player, the values of CPlayerInput::state and PlayerStart::state
enum ePLAYERINPUT {
	ePLAYERINPUT_PAD,
	ePLAYERINPUT_REPLAY,
	ePLAYERINPUT_RECORD,     // the pad, and the input is written down
	ePLAYERINPUT_AUTOSKATE,  // to autoskateTarget
	ePLAYERINPUT_ROUTE,      // the computer
	ePLAYERINPUT_TELEPORTED, // on to the end of the teleporter
	ePLAYERINPUT_REPLAYOVER,
	ePLAYERINPUT_TALK,
	ePLAYERINPUT_TALKWAIT,
	ePLAYERINPUT_TALKTURN,
	ePLAYERINPUT_VICTORY,
	ePLAYERINPUT_DEAD,
	ePLAYERINPUT_LOST,
	ePLAYERINPUT_EVENT
};

// What a computer player may do on its way to a node (PathNode::flags)
enum ePATHNODEFLAG {
	ePATHNODEFLAG_BOOST      = 1 << 0, // at a point that is locked on for 300 frames
	ePATHNODEFLAG_SPRAYLATE  = 1 << 2, // a tag that does not count, after 120 frames
	ePATHNODEFLAG_THROWBALL  = 1 << 3,
	ePATHNODEFLAG_SPRAY      = 1 << 4, // slowly
	ePATHNODEFLAG_USEITEM    = 1 << 5
};

// Reads the pad, a recording or the route of a computer player and hands the input to its CPlayer
struct CPlayerInput : CActBase {
	InputRecord   lastInput;      // 0x44, of the last frame
	BOOL   skipInput;             // 0x4C, for one frame: the pad is not read
	BOOL   atRecordStart;         // 0x50, a recording or a replay starts
	UINT   recordFramesLeft;      // 0x54, of record
	InputRecord * record;         // 0x58, the one that is read or written
	D3DVECTOR autoskateTarget;    // 0x5C
	int    freeStickAngle;        // 0x68, the angle of the stick in the world while the camera was free
	UINT   keepYawFrames;         // 0x6C, the frames in which the camera keeps its yaw
	struct Route * route;         // 0x70, of a computer player
	struct RouteEntry * routeEntry; // 0x74, its active entry
	SectionRegion * sectionRegion; // 0x78, in g_routeSectionManager
	DWORD  willPlayVictoryDance;  // 0x7C, for CPlayer::ResetAtStart
	int    pathGraph;             // 0x80, the graph of the path, -1 for none
	int    pathGoalNode;          // 0x84, the node of the path that holds the goal
	int    followedPlayer;        // 0x88, -1 for none
	D3DVECTOR pathGoal;           // 0x8C
	UINT   pathNodes[512];      // 0x98
	UINT   pathNodeCount;         // 0x898
	float * remainingLengths; // 0x89C, by node, during the search
	float  bestPathLength;        // 0x8A0
	UINT   controllerIndex;       // 0x8A4
	DWORD  team;                  // 0x8A8
	int    controller;            // 0x8AC
	DWORD  cutsceneActive;        // 0x8B0, a camera animation or eGLOBAL_COUNTDOWN has the controls
	UINT   state;                 // 0x8B4, ePLAYERINPUT
	UINT   dialogueAnimation;     // 0x8B8, index in g_dialogueAnimations
	UINT   stickAngle;            // 0x8BC, for CPlayer::StickAngle
	float  stickMagnitude;        // 0x8C0
	UINT   buttonMask;            // 0x8C4
	float  rightStickY;           // 0x8C8, past the dead zone, -1 to 1
	float  rightStickX;           // 0x8CC
	struct PlayerStart * playerMember;            // 0x8D0
	eACTID childActID;            // 0x8D4
	eACTID cameraActID;           // 0x8D8
	UINT   nodeFlags;             // 0x8DC, ePATHNODEFLAG of the node that a computer player steers to
	int    latestStickAngle;      // 0x8E0
	DWORD  previousStickAngle;    // 0x8E4, of the frame before

	virtual ~CPlayerInput();
	virtual void Exec0Default();
	virtual void Exec0Event() { this->Exec0Default(); }
	void ResetState();
	void StartMemberState(struct PlayerStart * member);
	void setWillPlayVictoryDance(BOOL bVal);
	void RequestVictoryAnimation();
	void SkipInput();
	BOOL IsConditionMet(struct PathGraph * condition);
	BOOL IsOnPath(struct PathGraph * graph);
	BOOL SearchGraph(struct PathGraph * graph, struct PathNode * node, D3DVECTOR * from, UINT * path, UINT depth, float length, D3DVECTOR * to, float * best, int graphIndex);
	BOOL IsOnGraph(struct PathGraph * graph);
	BOOL AreSectionsOpen(int * sectionIndices, int sectionCount);
	BOOL IsPathStillValid(struct RouteTarget * target);
	BOOL FindPath(struct RouteTarget * target, D3DVECTOR * from, D3DVECTOR * to);
	BOOL FindPathToTarget(struct RouteTarget * target);
	void FillComputerInput(InputRecord * input);

	// For CPlayerSlots
	CPlayerInput(CActBase * lpParent, eACTID ActID, eFLAGLIST Flags, struct PlayerSetup * slot);
	void RestartFromSlot(struct PlayerSetup * slot);
	void setAutoskate(D3DVECTOR * target);

	// For TalkCharLive
	void TurnTowards(D3DVECTOR * point, int state, int animation);
	void SetDialogueState(int State, int animation);
};

#include "../Core/CClothGrid.hpp"

// The members that hold these are UINT or int: the code compares movementState unsigned
enum MovementState {
	MOVESTATE_UNDEF     = 0,
	MOVESTATE_SKATE     = 1,
	MOVESTATE_AIR       = 2,
	MOVESTATE_GRIND     = 3,
	MOVESTATE_WALLRIDE  = 4,
	MOVESTATE_PIPESKATE = 5,
	MOVESTATE_PIPEAIR   = 6,
	MOVESTATE_HANDPLANT = 7,
	MOVESTATE_IDLE      = 8,
	MOVESTATE_DMGLIGHT  = 9,
	MOVESTATE_DMGHEAVY  = 10,
	MOVESTATE_DROWN     = 11,
	MOVESTATE_CLIMB     = 12,
	MOVESTATE_PITTOSTART = 13,
	MOVESTATE_RESPAWNATSTART = 14,
	MOVESTATE_PIT       = 15,
	MOVESTATE_RESPAWN   = 16,
	MOVESTATE_DROP      = 17,
	MOVESTATE_CRAWL     = 18,
	MOVESTATE_RISE      = 19,
	MOVESTATE_VICTORY   = 20,
	MOVESTATE_DEAD      = 21,
	MOVESTATE_LOSE      = 22,
	MOVESTATE_TALK      = 23,
	MOVESTATE_TALKWAIT  = 24,
	MOVESTATE_TALKTURN  = 25,
	MOVESTATE_CUTSCENE   = 26,
	MOVESTATE_EVENT     = 27
};

// The motions of a player: the row of g_playerAnimEntries. Those that end in BACKWARDS are for a player who faces
// backwards. A START comes ahead of the motion that it is named after. Rows that no code asks for have no name.
enum ePLAYERMOTION {
	ePLAYERMOTION_SKATE1,                           // the faster, the higher
	ePLAYERMOTION_SKATE2,
	ePLAYERMOTION_SKATE3,
	ePLAYERMOTION_SKATE4,
	ePLAYERMOTION_LEANRIGHTSLOW,
	ePLAYERMOTION_LEANRIGHT,
	ePLAYERMOTION_LEANLEFTSLOW,
	ePLAYERMOTION_LEANLEFT,
	ePLAYERMOTION_BOOST,
	ePLAYERMOTION_BRAKEMIDDLE = 0xB,
	ePLAYERMOTION_BRAKESLOW,
	ePLAYERMOTION_BRAKEFAST,
	ePLAYERMOTION_ROLL,
	ePLAYERMOTION_ROLLSLOPE,                        // on a slope
	ePLAYERMOTION_STILL = 0x12,                     // only its first frame
	ePLAYERMOTION_JUMPFASTSTART,
	ePLAYERMOTION_JUMPFAST,
	ePLAYERMOTION_JUMPFASTFALL,
	ePLAYERMOTION_LANDHIGH,
	ePLAYERMOTION_JUMPMIDDLESTART,
	ePLAYERMOTION_JUMPMIDDLE,
	ePLAYERMOTION_JUMPMIDDLEFALL,
	ePLAYERMOTION_LANDMIDDLE,
	ePLAYERMOTION_JUMPSLOWSTART,
	ePLAYERMOTION_JUMPSLOW,
	ePLAYERMOTION_JUMPSLOWFALL,
	ePLAYERMOTION_LANDLOW,
	ePLAYERMOTION_JUMPSTANDINGSTART,
	ePLAYERMOTION_JUMPSTANDING,
	ePLAYERMOTION_JUMPSTANDINGFALL,
	ePLAYERMOTION_LANDSTANDING,
	ePLAYERMOTION_FALL,
	ePLAYERMOTION_LANDLONGFALL,
	ePLAYERMOTION_LANDLONGFALLDUST,
	ePLAYERMOTION_JUMPTRICK1,                       // the X tricks too
	ePLAYERMOTION_JUMPTRICK2,
	ePLAYERMOTION_JUMPTRICK3,
	ePLAYERMOTION_JUMPTRICK4,
	ePLAYERMOTION_YTRICK1BACKWARDS,
	ePLAYERMOTION_YTRICK2BACKWARDS,
	ePLAYERMOTION_YTRICK3BACKWARDS,
	ePLAYERMOTION_YTRICK4BACKWARDS,
	ePLAYERMOTION_WALLRIDELEFTSTART,
	ePLAYERMOTION_WALLRIDELEFT,
	ePLAYERMOTION_WALLRIDELEFTDROP,
	ePLAYERMOTION_WALLRIDELEFTJUMP,
	ePLAYERMOTION_WALLRIDERIGHTSTART,
	ePLAYERMOTION_WALLRIDERIGHT,
	ePLAYERMOTION_WALLRIDERIGHTDROP,
	ePLAYERMOTION_WALLRIDERIGHTJUMP,
	ePLAYERMOTION_PUSHED,
	ePLAYERMOTION_HITLEFT,
	ePLAYERMOTION_HITRIGHT,
	ePLAYERMOTION_KNOCKBACKWARD,
	ePLAYERMOTION_FALLBACKWARD,
	ePLAYERMOTION_LANDBACKWARD,
	ePLAYERMOTION_KNOCKFORWARD,
	ePLAYERMOTION_FALLFORWARD,
	ePLAYERMOTION_LANDFORWARD,
	ePLAYERMOTION_FALLVOICE,
	ePLAYERMOTION_HALFPIPEUP,
	ePLAYERMOTION_HALFPIPEDOWN,
	ePLAYERMOTION_HALFPIPEPUSH,
	ePLAYERMOTION_HANDPLANT,
	ePLAYERMOTION_HANDPLANTHOLD,
	ePLAYERMOTION_HANDPLANTEND,
	ePLAYERMOTION_HANDPLANT2,
	ePLAYERMOTION_HANDPLANT2HOLD,
	ePLAYERMOTION_HANDPLANT2END,
	ePLAYERMOTION_SKATEBACKWARDS,
	ePLAYERMOTION_BRAKEBACKWARDS,                   // by any speed
	ePLAYERMOTION_BRAKEFASTBACKWARDS,
	ePLAYERMOTION_ROLLBACKWARDS,
	ePLAYERMOTION_STILLBACKWARDS,
	ePLAYERMOTION_JUMPSTARTBACKWARDS,               // after any speed
	ePLAYERMOTION_JUMPBACKWARDS,
	ePLAYERMOTION_JUMPFALLBACKWARDS,
	ePLAYERMOTION_JUMPLANDINGBACKWARDS,
	ePLAYERMOTION_FALLBACKWARDS,
	ePLAYERMOTION_LANDLONGFALLBACKWARDS,
	ePLAYERMOTION_LANDLONGFALLDUSTBACKWARDS,
	ePLAYERMOTION_JUMPTRICK1BACKWARDS,
	ePLAYERMOTION_JUMPTRICK2BACKWARDS,
	ePLAYERMOTION_JUMPTRICK3BACKWARDS,
	ePLAYERMOTION_JUMPTRICK4BACKWARDS,
	ePLAYERMOTION_YTRICK1,
	ePLAYERMOTION_YTRICK2,
	ePLAYERMOTION_YTRICK3,
	ePLAYERMOTION_YTRICK4,
	ePLAYERMOTION_WALLRIDELEFTSTARTBACKWARDS,
	ePLAYERMOTION_WALLRIDELEFTBACKWARDS,
	ePLAYERMOTION_WALLRIDELEFTDROPBACKWARDS,
	ePLAYERMOTION_WALLRIDELEFTJUMPBACKWARDS,
	ePLAYERMOTION_WALLRIDERIGHTSTARTBACKWARDS,
	ePLAYERMOTION_WALLRIDERIGHTBACKWARDS,
	ePLAYERMOTION_WALLRIDERIGHTDROPBACKWARDS,
	ePLAYERMOTION_WALLRIDERIGHTJUMPBACKWARDS,
	ePLAYERMOTION_PUSHEDBACKWARDS,
	ePLAYERMOTION_HITLEFTBACKWARDS,
	ePLAYERMOTION_HITRIGHTBACKWARDS,
	ePLAYERMOTION_KNOCKFORWARDBACKWARDS,
	ePLAYERMOTION_FALLFORWARDBACKWARDS,
	ePLAYERMOTION_LANDFORWARDBACKWARDS,
	ePLAYERMOTION_KNOCKBACKWARDBACKWARDS,
	ePLAYERMOTION_FALLBACKWARDBACKWARDS,
	ePLAYERMOTION_LANDBACKWARDBACKWARDS,
	ePLAYERMOTION_FALLVOICEBACKWARDS,
	ePLAYERMOTION_HALFPIPEUPBACKWARDS,
	ePLAYERMOTION_HALFPIPEDOWNBACKWARDS,
	ePLAYERMOTION_HALFPIPEPUSHBACKWARDS,
	ePLAYERMOTION_HANDPLANTBACKWARDS,
	ePLAYERMOTION_HANDPLANTHOLDBACKWARDS,
	ePLAYERMOTION_HANDPLANTENDBACKWARDS,
	ePLAYERMOTION_HANDPLANT2BACKWARDS,
	ePLAYERMOTION_HANDPLANT2HOLDBACKWARDS,
	ePLAYERMOTION_HANDPLANT2ENDBACKWARDS,
	ePLAYERMOTION_SLIPUP,
	ePLAYERMOTION_SLIPDOWN,
	ePLAYERMOTION_TURNROUND,
	ePLAYERMOTION_TURNROUNDBACKWARDS,
	ePLAYERMOTION_JUMPTURNSTARTBACKWARDS,
	ePLAYERMOTION_JUMPTURNBACKWARDS,
	ePLAYERMOTION_JUMPTURNSTART,
	ePLAYERMOTION_JUMPTURN,
	ePLAYERMOTION_GRIND1START,
	ePLAYERMOTION_GRIND1,
	ePLAYERMOTION_GRIND1JUMP,
	ePLAYERMOTION_GRIND1TURNBACKWARDS,
	ePLAYERMOTION_GRIND2NEXT,
	ePLAYERMOTION_GRIND1STARTBACKWARDS,
	ePLAYERMOTION_GRIND1BACKWARDS,
	ePLAYERMOTION_GRIND1JUMPBACKWARDS,
	ePLAYERMOTION_GRIND2TURN,
	ePLAYERMOTION_GRIND2NEXTBACKWARDS,
	ePLAYERMOTION_GRIND2START,
	ePLAYERMOTION_GRIND2,
	ePLAYERMOTION_GRIND2JUMP,
	ePLAYERMOTION_GRIND2TURNBACKWARDS,
	ePLAYERMOTION_GRIND3NEXT,
	ePLAYERMOTION_GRIND2STARTBACKWARDS,
	ePLAYERMOTION_GRIND2BACKWARDS,
	ePLAYERMOTION_GRIND2JUMPBACKWARDS,
	ePLAYERMOTION_GRIND3TURN,
	ePLAYERMOTION_GRIND3NEXTBACKWARDS,
	ePLAYERMOTION_GRIND3START,
	ePLAYERMOTION_GRIND3,
	ePLAYERMOTION_GRIND3JUMP,
	ePLAYERMOTION_GRIND3TURNBACKWARDS,
	ePLAYERMOTION_GRIND4NEXT,
	ePLAYERMOTION_GRIND3STARTBACKWARDS,
	ePLAYERMOTION_GRIND3BACKWARDS,
	ePLAYERMOTION_GRIND3JUMPBACKWARDS,
	ePLAYERMOTION_GRIND4TURN,
	ePLAYERMOTION_GRIND4NEXTBACKWARDS,
	ePLAYERMOTION_GRIND4START,
	ePLAYERMOTION_GRIND4,
	ePLAYERMOTION_GRIND4JUMP,
	ePLAYERMOTION_GRIND4TURNBACKWARDS,
	ePLAYERMOTION_GRIND5NEXT,
	ePLAYERMOTION_GRIND4STARTBACKWARDS,
	ePLAYERMOTION_GRIND4BACKWARDS,
	ePLAYERMOTION_GRIND4JUMPBACKWARDS,
	ePLAYERMOTION_GRIND5TURN,
	ePLAYERMOTION_GRIND5NEXTBACKWARDS,
	ePLAYERMOTION_GRIND5START,
	ePLAYERMOTION_GRIND5,
	ePLAYERMOTION_GRIND5JUMP,
	ePLAYERMOTION_GRIND5TURNBACKWARDS,
	ePLAYERMOTION_GRIND6NEXT,
	ePLAYERMOTION_GRIND5STARTBACKWARDS,
	ePLAYERMOTION_GRIND5BACKWARDS,
	ePLAYERMOTION_GRIND5JUMPBACKWARDS,
	ePLAYERMOTION_GRIND6TURN,
	ePLAYERMOTION_GRIND6NEXTBACKWARDS,
	ePLAYERMOTION_GRIND6START,
	ePLAYERMOTION_GRIND6,
	ePLAYERMOTION_GRIND6JUMP,
	ePLAYERMOTION_GRIND6TURNBACKWARDS,
	ePLAYERMOTION_GRIND1NEXT,
	ePLAYERMOTION_GRIND6STARTBACKWARDS,
	ePLAYERMOTION_GRIND6BACKWARDS,
	ePLAYERMOTION_GRIND6JUMPBACKWARDS,
	ePLAYERMOTION_GRIND1TURN,
	ePLAYERMOTION_GRIND1NEXTBACKWARDS,
	ePLAYERMOTION_GRINDFRONT1START,
	ePLAYERMOTION_GRINDFRONT1,
	ePLAYERMOTION_GRINDFRONT1JUMP,
	ePLAYERMOTION_GRINDSIDE1BACKWARDS,              // the same for the six tricks
	ePLAYERMOTION_GRINDSIDE1,
	ePLAYERMOTION_GRINDFRONT2START,
	ePLAYERMOTION_GRINDFRONT2,
	ePLAYERMOTION_GRINDFRONT2JUMP,
	ePLAYERMOTION_GRINDSIDE2BACKWARDS,
	ePLAYERMOTION_GRINDSIDE2,
	ePLAYERMOTION_BACKFLIP = 0xC9,
	ePLAYERMOTION_NEARENEMY1BUMP,
	ePLAYERMOTION_NEARENEMY1,
	ePLAYERMOTION_NEARENEMY1BUMPSTART,
	ePLAYERMOTION_NEARENEMY2BUMP,
	ePLAYERMOTION_NEARENEMY2,
	ePLAYERMOTION_NEARENEMY2BUMPSTART,
	ePLAYERMOTION_BUMPFRONTRIGHT,
	ePLAYERMOTION_BUMPFRONTLEFT,
	ePLAYERMOTION_BUMPREARRIGHT,
	ePLAYERMOTION_BUMPREARLEFT,
	ePLAYERMOTION_BUMPRIGHT,
	ePLAYERMOTION_BUMPLEFT,
	ePLAYERMOTION_BUMP1,
	ePLAYERMOTION_BUMP2,
	ePLAYERMOTION_STAND,
	ePLAYERMOTION_IDLE,
	ePLAYERMOTION_LONGIDLE,
	ePLAYERMOTION_HITSIDE,
	ePLAYERMOTION_HITREARSIDE,
	ePLAYERMOTION_HITREAR,
	ePLAYERMOTION_HITFRONT,
	ePLAYERMOTION_DROP,
	ePLAYERMOTION_LIE,
	ePLAYERMOTION_CRAWL,
	ePLAYERMOTION_RISE,
	ePLAYERMOTION_LOSESTART,
	ePLAYERMOTION_LOSE,
	ePLAYERMOTION_VICTORY,
	ePLAYERMOTION_DIE,
	ePLAYERMOTION_DROWN,
	ePLAYERMOTION_CLIMB,
	ePLAYERMOTION_SHORTVICTORYSTART = 0xEB,
	ePLAYERMOTION_SHORTVICTORY,
	ePLAYERMOTION_BURN = 0xEE,                      // laid over the others, as those that follow
	ePLAYERMOTION_HOLD,
	ePLAYERMOTION_SPRAY,
	ePLAYERMOTION_SPRAYLOW,
	ePLAYERMOTION_SPRAYHIGH,
	ePLAYERMOTION_SPRAYBEHINDLEFT,
	ePLAYERMOTION_SPRAYBEHINDRIGHT,
	ePLAYERMOTION_SPRAYLEFT,
	ePLAYERMOTION_SPRAYRIGHT,
	ePLAYERMOTION_AIRHITLEFT,
	ePLAYERMOTION_AIRHITRIGHT,
	ePLAYERMOTION_STANDNOTTIRED,                    // the same without a tired one
	ePLAYERMOTION_BODYTHROWAHEAD,                   // with the whole body, by the direction, eTHROW
	ePLAYERMOTION_BODYTHROWAHEADLEFT,
	ePLAYERMOTION_BODYTHROWAHEADRIGHT,
	ePLAYERMOTION_BODYTHROWLEFT,
	ePLAYERMOTION_BODYTHROWRIGHT,
	ePLAYERMOTION_BODYTHROWBEHINDLEFT,
	ePLAYERMOTION_BODYTHROWBEHINDRIGHT,
	ePLAYERMOTION_BODYTHROWBEHIND,
	ePLAYERMOTION_THROWAHEAD,                       // laid over the others, by the direction, eTHROW
	ePLAYERMOTION_THROWAHEADLEFT,
	ePLAYERMOTION_THROWAHEADRIGHT,
	ePLAYERMOTION_THROWLEFT,
	ePLAYERMOTION_THROWRIGHT,
	ePLAYERMOTION_THROWBEHINDLEFT,
	ePLAYERMOTION_THROWBEHINDRIGHT,
	ePLAYERMOTION_THROWBEHIND,
	ePLAYERMOTION_CATCHBALL,
	ePLAYERMOTION_CATCHBALLLEFT,
	ePLAYERMOTION_CATCHBALLRIGHT,
	ePLAYERMOTION_CATCHBALL1,
	ePLAYERMOTION_CATCHBALL2,
	ePLAYERMOTION_CARRYBALL,
	ePLAYERMOTION_STANDWITHBALL,
	ePLAYERMOTION_IDLEWITHBALL,
	ePLAYERMOTION_TAKEBALL,
	ePLAYERMOTION_TAKEBALLBACKWARDS,
	ePLAYERMOTION_CANWINDUP = 0x11B,
	ePLAYERMOTION_CANTHROW,
	ePLAYERMOTION_CANWAIT,
	ePLAYERMOTION_CANCATCH,
	ePLAYERMOTION_SLIDESTART,
	ePLAYERMOTION_SLIDE,
	ePLAYERMOTION_SLIDEEND,
	ePLAYERMOTION_SLIDESTARTBACKWARDS,
	ePLAYERMOTION_SLIDEBACKWARDS,
	ePLAYERMOTION_SLIDEENDBACKWARDS,
	ePLAYERMOTION_TIRED
};

// The player's animations: the row of g_playerStateEntries
enum ePLAYERANIMATION {
	ePLAYERANIMATION_STAND,
	ePLAYERANIMATION_TIRED,                      // after a hit, until the player is no more tired
	ePLAYERANIMATION_IDLE,
	ePLAYERANIMATION_LONGIDLE,
	ePLAYERANIMATION_ROLL,                       // without the stick
	ePLAYERANIMATION_SKATE               = 6,
	ePLAYERANIMATION_SKATEFAST,
	ePLAYERANIMATION_HALFPIPE            = 9,
	ePLAYERANIMATION_HALFPIPEPUSH,
	ePLAYERANIMATION_SLIPUP,                     // on a surface that slides, facing up the slope
	ePLAYERANIMATION_SLIPDOWN,
	ePLAYERANIMATION_BRAKEMIDDLE         = 0xE,  // by the speed
	ePLAYERANIMATION_BRAKESLOW,
	ePLAYERANIMATION_BRAKEFAST,
	ePLAYERANIMATION_TURNROUND,
	ePLAYERANIMATION_BRAKEBACKWARDS,
	ePLAYERANIMATION_JUMPTURN,
	ePLAYERANIMATION_JUMPTURNFALL,
	ePLAYERANIMATION_LOSE,
	ePLAYERANIMATION_DIE,
	ePLAYERANIMATION_VICTORY,
	// Six tricks on a rail, which ones the file of the character says, as it does their names. Each has the turns
	// into it, the jump off, plain and with a turn, and the fall
	ePLAYERANIMATION_GRIND1,
	ePLAYERANIMATION_GRIND1SIDE1,
	ePLAYERANIMATION_GRIND1SIDE2,
	ePLAYERANIMATION_GRIND1TURN,
	ePLAYERANIMATION_GRIND1NEXT,
	ePLAYERANIMATION_GRIND1JUMP,
	ePLAYERANIMATION_GRIND1JUMPTURN,
	ePLAYERANIMATION_GRIND1FALL,
	ePLAYERANIMATION_GRIND2,
	ePLAYERANIMATION_GRIND2SIDE1,
	ePLAYERANIMATION_GRIND2SIDE2,
	ePLAYERANIMATION_GRIND2TURN,
	ePLAYERANIMATION_GRIND2NEXT,
	ePLAYERANIMATION_GRIND2JUMP,
	ePLAYERANIMATION_GRIND2JUMPTURN,
	ePLAYERANIMATION_GRIND2FALL,
	ePLAYERANIMATION_GRIND3,
	ePLAYERANIMATION_GRIND3SIDE1,
	ePLAYERANIMATION_GRIND3SIDE2,
	ePLAYERANIMATION_GRIND3TURN,
	ePLAYERANIMATION_GRIND3NEXT,
	ePLAYERANIMATION_GRIND3JUMP,
	ePLAYERANIMATION_GRIND3JUMPTURN,
	ePLAYERANIMATION_GRIND3FALL,
	ePLAYERANIMATION_GRIND4,
	ePLAYERANIMATION_GRIND4SIDE1,
	ePLAYERANIMATION_GRIND4SIDE2,
	ePLAYERANIMATION_GRIND4TURN,
	ePLAYERANIMATION_GRIND4NEXT,
	ePLAYERANIMATION_GRIND4JUMP,
	ePLAYERANIMATION_GRIND4JUMPTURN,
	ePLAYERANIMATION_GRIND4FALL,
	ePLAYERANIMATION_GRIND5,
	ePLAYERANIMATION_GRIND5SIDE1,
	ePLAYERANIMATION_GRIND5SIDE2,
	ePLAYERANIMATION_GRIND5TURN,
	ePLAYERANIMATION_GRIND5NEXT,
	ePLAYERANIMATION_GRIND5JUMP,
	ePLAYERANIMATION_GRIND5JUMPTURN,
	ePLAYERANIMATION_GRIND5FALL,
	ePLAYERANIMATION_GRIND6,
	ePLAYERANIMATION_GRIND6SIDE1,
	ePLAYERANIMATION_GRIND6SIDE2,
	ePLAYERANIMATION_GRIND6TURN,
	ePLAYERANIMATION_GRIND6NEXT,
	ePLAYERANIMATION_GRIND6JUMP,
	ePLAYERANIMATION_GRIND6JUMPTURN,
	ePLAYERANIMATION_GRIND6FALL,
	ePLAYERANIMATION_GRINDFRONT1,                // the first on a rail, facing ahead
	ePLAYERANIMATION_GRINDFRONT1JUMP,
	ePLAYERANIMATION_GRINDFRONT1JUMPTURN,
	ePLAYERANIMATION_GRINDFRONT1FALL,
	ePLAYERANIMATION_GRINDFRONT2,
	ePLAYERANIMATION_GRINDFRONT2JUMP,
	ePLAYERANIMATION_GRINDFRONT2JUMPTURN,
	ePLAYERANIMATION_GRINDFRONT2FALL,
	ePLAYERANIMATION_WALLRIDELEFT        = 0x50,  // the wall on the left
	ePLAYERANIMATION_WALLRIDERIGHT       = 0x55,
	ePLAYERANIMATION_JUMPTRICK1          = 0x5A,
	ePLAYERANIMATION_JUMPTRICK2,
	ePLAYERANIMATION_JUMPTRICK3,
	ePLAYERANIMATION_JUMPTRICK4,
	ePLAYERANIMATION_XTRICK1,
	ePLAYERANIMATION_XTRICK2,
	ePLAYERANIMATION_XTRICK3,
	ePLAYERANIMATION_XTRICK4,
	ePLAYERANIMATION_YTRICK1             = 0x66,
	ePLAYERANIMATION_YTRICK2,
	ePLAYERANIMATION_YTRICK3,
	ePLAYERANIMATION_YTRICK4,
	ePLAYERANIMATION_JUMPFAST,                   // by the speed at the jump
	ePLAYERANIMATION_JUMPFASTFALL,
	ePLAYERANIMATION_LANDHIGH,                   // eLANDING
	ePLAYERANIMATION_JUMPMIDDLE,
	ePLAYERANIMATION_JUMPMIDDLEFALL,
	ePLAYERANIMATION_LANDMIDDLE,
	ePLAYERANIMATION_JUMPSLOW,
	ePLAYERANIMATION_JUMPSLOWFALL,
	ePLAYERANIMATION_LANDLOW,
	ePLAYERANIMATION_JUMPSTANDING,
	ePLAYERANIMATION_JUMPSTANDINGFALL,
	ePLAYERANIMATION_BACKFLIP            = 0x77,
	ePLAYERANIMATION_HANDPLANT,
	ePLAYERANIMATION_HANDPLANTHOLD,
	ePLAYERANIMATION_HANDPLANTEND,
	ePLAYERANIMATION_FALL                = 0x7E,
	ePLAYERANIMATION_LANDLONGFALL,
	ePLAYERANIMATION_LONGFALL,
	ePLAYERANIMATION_CRASH,
	ePLAYERANIMATION_SLIDE               = 0x83,
	ePLAYERANIMATION_SLIDEEND,
	ePLAYERANIMATION_NEARENEMY1,                 // when an enemy is touched, and the next when one is bumped into meanwhile
	ePLAYERANIMATION_NEARENEMY1BUMP,
	ePLAYERANIMATION_NEARENEMY2,
	ePLAYERANIMATION_NEARENEMY2BUMP,
	ePLAYERANIMATION_BUMPFRONTRIGHT,
	ePLAYERANIMATION_BUMPFRONTLEFT,
	ePLAYERANIMATION_BUMPREARRIGHT,
	ePLAYERANIMATION_BUMPREARLEFT,
	ePLAYERANIMATION_BUMPRIGHT,
	ePLAYERANIMATION_BUMPLEFT,
	ePLAYERANIMATION_BUMP1,
	ePLAYERANIMATION_BUMP2,
	ePLAYERANIMATION_HITSIDE,
	ePLAYERANIMATION_HITREARSIDE,
	ePLAYERANIMATION_HITREAR             = 0x94,
	ePLAYERANIMATION_HITFRONT,
	ePLAYERANIMATION_KNOCKBACKWARD,
	ePLAYERANIMATION_FALLBACKWARD,
	ePLAYERANIMATION_LANDBACKWARD,
	ePLAYERANIMATION_KNOCKFORWARD,
	ePLAYERANIMATION_FALLFORWARD,
	ePLAYERANIMATION_LANDFORWARD,
	ePLAYERANIMATION_FALLVOICE,                  // with the voice of a long fall
	ePLAYERANIMATION_DROWN,
	ePLAYERANIMATION_CLIMB,
	ePLAYERANIMATION_RESPAWN,
	ePLAYERANIMATION_AIRHIT,
	ePLAYERANIMATION_AIRHITLEFT,
	ePLAYERANIMATION_AIRHITRIGHT,
	ePLAYERANIMATION_PUSHED,
	ePLAYERANIMATION_HITLEFT,
	ePLAYERANIMATION_HITRIGHT,
	ePLAYERANIMATION_DROP,
	ePLAYERANIMATION_LIE,
	ePLAYERANIMATION_CRAWL,
	ePLAYERANIMATION_RISE,
	ePLAYERANIMATION_THROWAHEAD         = 0xB0, // by the direction, eTHROW
	ePLAYERANIMATION_THROWAHEADLEFT,
	ePLAYERANIMATION_THROWAHEADRIGHT,
	ePLAYERANIMATION_THROWLEFT,
	ePLAYERANIMATION_THROWRIGHT,
	ePLAYERANIMATION_THROWBEHINDLEFT,
	ePLAYERANIMATION_THROWBEHINDRIGHT,
	ePLAYERANIMATION_THROWBEHIND,
	ePLAYERANIMATION_SHORTVICTORY,
	ePLAYERANIMATION_STANDWITHBALL,
	ePLAYERANIMATION_IDLEWITHBALL,
	ePLAYERANIMATION_CANWINDUP           = 0xBF, // the can thrown from player to player
	ePLAYERANIMATION_CANTHROW,
	ePLAYERANIMATION_CANWAIT,
	ePLAYERANIMATION_CANCATCH,
	ePLAYERANIMATION_EVENT,
	ePLAYERANIMATION_CATCHBALL1,
	ePLAYERANIMATION_CATCHBALL2,
	ePLAYERANIMATION_TAKEBALL
};

enum {
	AIRPHASE_RISES,
	AIRPHASE_TOP,
	AIRPHASE_FALLS
};

// How far a fall has come: each has its animation and its landing
enum {
	AIRSTATE_JUMP,
	AIRSTATE_FALL,
	AIRSTATE_FALL2, // 25 further down
	AIRSTATE_FALL3, // 200, with a voice
	AIRSTATE_FALL4  // 125
};

// The kinds of jump, by g_jumpFlags; the kinds 4, 7 and 8 are not used
enum eJUMP {
	eJUMP_GROUND,
	eJUMP_WALL,
	eJUMP_RAIL,
	eJUMP_BACKFLIP,        // off a vertical rail
	eJUMP_FALL     = 5,
	eJUMP_FALLOFFWALL,
	eJUMP_DROPOFFRAIL = 9  // bumped into something, or stopped
};

// What an animation of the player switches on (CPlayer::animationFlags)
enum eANIMFLAG {
	eANIMFLAG_GRIND0     = 1 <<  0, // sparks at a foot, and the sound of the grind
	eANIMFLAG_GRIND1     = 1 <<  1,
	eANIMFLAG_SKATETRAIL = 1 <<  2,
	eANIMFLAG_DUST0      = 1 <<  3, // at a foot
	eANIMFLAG_DUST1      = 1 <<  4,
	eANIMFLAG_SPRAYAIR   = 1 <<  5,
	eANIMFLAG_SPRAYTAG   = 1 <<  6,
	eANIMFLAG_TIRED      = 1 <<  7, // the sound of a tired player
	eANIMFLAG_VOICE      = 1 <<  8,
	eANIMFLAG_SLIDEDUST0 = 1 <<  9,
	eANIMFLAG_SLIDEDUST1 = 1 << 10,
	eANIMFLAG_SLIDE0     = 1 << 11, // sparks and the sound of the slide
	eANIMFLAG_SLIDE1     = 1 << 12,
	eANIMFLAG_RIBBONS    = 1 << 13,
	eANIMFLAG_HEADWIND   = 1 << 14
};

// What CPlayer::SetUpJump sets up, the bits of g_jumpFlags. Nothing reads the others.
enum eJUMPFLAG {
	eJUMPFLAG_HOP            = 1 << 0,
	eJUMPFLAG_FALL           = 1 << 1,
	eJUMPFLAG_DROP           = 1 << 2,
	eJUMPFLAG_BACKFLIP       = 1 << 4,
	eJUMPFLAG_TRICK          = 1 << 5,  // the hop becomes an air trick with enough speed
	eJUMPFLAG_ACCELERATE     = 1 << 6,  // AccelerateWhileHeld
	eJUMPFLAG_TAKEOFFPITCH   = 1 << 11, // SetTakeoffPitch
	eJUMPFLAG_STEER          = 1 << 13,
	eJUMPFLAG_SAVEDPITCH     = 1 << 14,
	eJUMPFLAG_RAILFRONTONLY  = 1 << 16,
	eJUMPFLAG_IGNOREHALFPIPE = 1 << 17
};

// How EnterSkate lands the player
enum eLANDING {
	eLANDING_NONE,
	eLANDING_PLAIN,        // as eLANDING_NONE: without an animation
	eLANDING_HIGH,         // fell 40 or more
	eLANDING_MIDDLE,       // 20 to 40
	eLANDING_LOW,          // 5 to 20
	eLANDING_LONGFALL = 8,
	eLANDING_HURT,         // costs stamina and half the speed
	eLANDING_CRASH         // CrashLand
};

enum CameraMode {
	CAMMODE_CUTSCENE           = 0,
	CAMMODE_VICTORY            = 1,
	CAMMODE_GAMEOVER           = 2,
	CAMMODE_DEFAULT            = 3,
	CAMMODE_WALLRIDE           = 4,
	CAMMODE_GRIND              = 5,
	CAMMODE_HALFPIPEAIR        = 6,
	CAMMODE_HANDPLANT          = 7,
	CAMMODE_LOCKON             = 9,
	CAMMODE_CAMERAREGION       = 10,
	CAMMODE_STAGEFALL          = 11,
	CAMMODE_TALK               = 12,
	CAMMODE_GRAFFITI           = 13,
	CAMMODE_FIRSTPERSON        = 14,
	CAMMODE_NONE               = 15   // of a new PlayerCamera
};

enum ItemId {
	ITEM_NONE         = -1,
	ITEM_BOOSTDASH    = 0,
	ITEM_CROSSHAIR    = 1,
	ITEM_INVINCIBILITY = 2,
	ITEM_MINE         = 3,
	ITEM_BOMB1        = 4,
	ITEM_BOMB2        = 5,
	ITEM_BOMB3        = 6,
	ITEM_INVISIBLE    = 7,
	ITEM_CAN1         = 8,
	ITEM_CAN20        = 9,
	ITEM_BALL         = 10,
	ITEM_EMPTY        = 11
};

// What CPlayer::UseDefaultStats sets
extern PlayerStats g_defaultStats;

// What is the same for all characters: g_playerParams
struct PlayerParams {
	int   invulnerableTime; // 0x00, the frames after a hit in which nothing hurts
	int   holdDamageTime; // 0x04, the frames of a hold before it costs stamina
	int   unused_0x08;     // 0x08
	float unused_0x0C;      // 0x0C
	float unused_0x10;     // 0x10
	float slideMinSpeed; // 0x14, the speed from which a slide can start
	float slideDecelFrames;  // 0x18, the frames in which a slide comes to a stop
	float slideSpeedLoss; // 0x1C, the speed lost when a slide starts
	int   boostTime; // 0x20, in frames
	float brakeDecelFrames;  // 0x24, the frames in which braking from full speed comes to a stop
	float brakeFastSpeed; // 0x28, below it brakeFastDecelFrames holds, and so on
	float brakeFastDecelFrames;  // 0x2C
	float brakeMidSpeed; // 0x30
	float brakeMidDecelFrames;  // 0x34
	float brakeSlowSpeed; // 0x38
	float brakeSlowDecelFrames;  // 0x3C
	float brakeReverseDecelFrames;  // 0x40, when the player goes backwards
	float unused_0x44;     // 0x44
	float unused_0x48;         // 0x48
	int   idleTime; // 0x4C, the frames before the first idle animation
	int   longIdleTime; // 0x50, and before the second
	int   unused_0x54;          // 0x54
	int   unused_0x58;           // 0x58
	float unused_0x5C;           // 0x5C
	int   turnStep; // 0x60, for TurnToStick
	int   turnLimit; // 0x64
	float turnScale; // 0x68
	int   unused_0x6C;         // 0x6C
	int   unused_0x70;          // 0x70
	float unused_0x74;          // 0x74
	float slideUpSpeedLimit; // 0x78, on a slide surface that goes up
	float slideDownSpeedLimit; // 0x7C, and down
	float speedLimit; // 0x80, also the speed that ResetBoost sets
	float downSpeedLimit; // 0x84, downhill, from slopeLimit on
	int   slopeLimit; // 0x88
	float brakeStep; // 0x8C
	float slowSpeed; // 0x90
	float slowStep; // 0x94
	int   downFullSlope; // 0x98
	float downAccel; // 0x9C
	int   upFullSlope; // 0xA0
	float upBrake; // 0xA4
	float unused_0xA8;          // 0xA8
	int   turnBrakeAngle; // 0xAC
	float turnBrakeStep; // 0xB0
	int   wallrideTime; // 0xB4, in frames
	float unused_0xB8;          // 0xB8
	float unused_0xBC;           // 0xBC
	float unused_0xC0;         // 0xC0
	int   unused_0xC4;            // 0xC4
	int   unused_0xC8;             // 0xC8
	float unused_0xCC;             // 0xCC
	float unused_0xD0;    // 0xD0
	float unused_0xD4;       // 0xD4
	float unused_0xD8;    // 0xD8
	int   unused_0xDC;       // 0xDC
	int   unused_0xE0;        // 0xE0
	float unused_0xE4;        // 0xE4
	float unused_0xE8;    // 0xE8
	float unused_0xEC;       // 0xEC
	float hitDecelFrames; // 0xF0, the frames in which a hit brings the player to a stop
	float reverseHitDecelFrames;     // 0xF4, for the hits that turn the speed round, and CrashLand
	int   railHeadingLimit; // 0xF8, the largest angle between the heading and a rail on the ground
	int   unused_0xFC;        // 0xFC
	int   unused_0x100;        // 0x100
	int   dashTime; // 0x104, in frames, of its cooldown too
	float dashAccelScale; // 0x108, for the acceleration during a dash
	float halfpipeSpeedBase; // 0x10C
	float boostHalfpipeSpeedScale; // 0x110
	float boostHalfpipeSpeedBase; // 0x114
	float halfpipeSpeedScale; // 0x118
	int   canStamina; // 0x11C, what a red can gives
};

struct ColliderCylinder;
struct CSysRacePathManagerMember;

struct CPlayer : CPlayerBase {
	enum {
		HANDPLANT_STARTS,
		HANDPLANT_HOLDS,
		HANDPLANT_ENDS
	};

	// How far an animation with a follow-up is (blendPhase)
	enum {
		BLENDPHASE_FIRST,
		BLENDPHASE_BLENDS,
		BLENDPHASE_FOLLOWS
	};

	struct AttachPoint * attachPoints; // 0x4C, by ePLAYERPOINT, from PlayerStatsBlock
	struct AnimationPartRecord * animationParts; // 0x50, from PlayerStatsBlock
	struct PlayerPart * parts; // 0x54, ten, from PlayerStatsBlock
	int *     comboStarts;     // 0x58, from PlayerTables
	UINT (*   popupTable)[2]; // 0x5C, from PlayerTables
	D3DVECTOR * backTagCorners; // 0x60, from PlayerTables
	GrindPathRow * grindPathRows;       // 0x64, from PlayerTables
	struct FrameFlagLists * frameFlagLists; // 0x68, from PlayerTables
	int       randomSeed; // 0x6C
	struct ICurve * jumpCurve; // 0x70, of 13 points
	int       jumpCurveCount; // 0x74
	struct ICurve * unusedBlendCurve;      // 0x78, of 11 points
	int       unusedBlendCurveCount;      // 0x7C
	struct ICurve * blendCurve; // 0x80, of 11 points
	int       blendCurveCount; // 0x84
	float     stickMagnitudeHistory[18]; // 0x88, [0] is the last one
	int       stickAngleHistory[18]; // 0xD0, [0] is the last one
	int       animationLocked; // 0x118
	int       requestedAnimation; // 0x11C, ePLAYERANIMATION
	int       braking; // 0x120
	int       brakeAnimationActive;       // 0x124
	int       turningAround;       // 0x128
	float     deceleration; // 0x12C
	float     skateLean; // 0x130
	int       stickReleased; // 0x134
	int       victoryAnimationStarted; // 0x138
	D3DVECTOR bodyPoints[5]; // 0x13C
	D3DVECTOR bodyPoint5; // 0x178
	D3DVECTOR bodyPoint6; // 0x184
	D3DVECTOR triangleMove; // 0x190
	int       triangleTurn; // 0x19C
	D3DVECTOR triangleOffset; // 0x1A0
	D3DVECTOR contactPush; // 0x1AC, out of another player
	BOOL      hasPointRailBonus; // 0x1B8
	float     stageQueryRadius; // 0x1BC
	CollisionQuery stageQuery; // 0x1C0, the stage around the player, by stageQueryRadius
	CollisionQuery lipQuery;  // 0x204, around lipPoint
	ColliderSphere * colliderSphere1; // 0x248
	ColliderSphereQuery sphereQuery; // 0x24C
	ColliderCylinder * colliderCylinder1; // 0x270
	ColliderCylinderQuery cylinderQuery; // 0x274
	int       contactController; // 0x298
	int       contactTeam; // 0x29C
	PlayerParams * params; // 0x2A0
	PlayerStats * characterStats;  // 0x2A4
	D3DVECTOR * probePoints;     // 0x2A8, from PlayerStatsBlock
	ColliderSphere * colliderSphereTemplate; // 0x2AC
	ColliderCylinder * colliderCylinderTemplate; // 0x2B0
	TagQuery  tagQuery; // 0x2B4
	struct PortalMember * portalMember; // 0x2D0
	struct PlaneRegionMember * planeRegionMember; // 0x2D4
	struct BoxAreaMember * boxRegionMember; // 0x2D8
	int       talking; // 0x2DC
	int       talkCharacter; // 0x2E0
	int       talkPrompt; // 0x2E4
	TalkTrigger talkTrigger; // 0x2E8
	void *    routeSectionMember; // 0x320
	int       ownLockOnPoint; // 0x324
	PointQuery lockOnQuery; // 0x328
	struct ExitNameMember * exitNameRegionMember; // 0x394
	int       exitNameShown; // 0x398
	int       unused_0x39C;         // 0x39C
	DWORD     unused_0x3A0[3];
	int       racePlaneCrossed; // 0x3AC
	int       wrongWayShown; // 0x3B0
	UINT      wrongWayFrames; // 0x3B4
	D3DVECTOR racePlaneNormal; // 0x3B8, of the plane that was crossed
	struct CameraRegionMember * cameraRegionMember; // 0x3C4
	struct DeathWarpMember * deathWarpMember; // 0x3C8
	int       deathWarpId; // 0x3CC, eDEATHWARP
	D3DVECTOR deathWarpHit; // 0x3D0
	D3DVECTOR deathWarpPosition; // 0x3DC
	float     respawnStepX; // 0x3E8
	float     respawnStepY; // 0x3EC
	float     respawnStepZ; // 0x3F0
	int       deathWarpAngles[3]; // 0x3F4
	int       deathWarpSection; // 0x400
	D3DVECTOR startPosition; // 0x404, from SaveStart
	int       startAngles[3]; // 0x410, from SaveStart
	int       startSection; // 0x41C, of the race, from SaveStart
	ChallengeMember * challengeRegionMember; // 0x420
	int       ballRibbonOn; // 0x424
	eACTID    ballRibbon; // 0x428
	int       ribbonsOn; // 0x42C
	eACTID    ribbonA; // 0x430
	eACTID    ribbonB; // 0x434
	int       hasSprayCan; // 0x438
	UINT      sprayCanFrames; // 0x43C, the frames before a held spray empties a can
	D3DVECTOR sprayTarget; // 0x440, the mark that is sprayed
	UINT      sprayDelay; // 0x44C, the frames before the next spray
	int       sprayTagId; // 0x450
	int       tagSizeShown;    // 0x454
	int       tagMenuShown; // 0x458
	int       markTargetShown;  // 0x45C
	int       markTargetId;  // 0x460
	struct TagPointBlock * tagOutline; // 0x464, of the tag that is sprayed, its points in the world
	int       outlineTagId; // 0x468
	struct TagData * backTag; // 0x46C, the tag on the player's back
	int       bumped; // 0x470
	int       bumpAnimation; // 0x474
	int       holdDamageTimer; // 0x478
	Motion *  animationFiles[329]; // 0x47C
	Motion * currentPose; // 0x9A0
	Motion * previousPose; // 0x9A4
	Motion * scratchPoseA; // 0x9A8
	Motion * scratchPoseB; // 0x9AC
	Motion * slowSkatePose; // 0x9B0
	Motion * fastSkatePose; // 0x9B4
	Motion * scratchPoseC;       // 0x9B8
	Motion *  scratchPoseD;       // 0x9BC
	float     blendWeight; // 0x9C0
	int       blendPhase; // 0x9C4, BLENDPHASE_
	float       blendFromFrame; // 0x9C8
	float       blendProgress; // 0x9CC
	float     fastSkateBlend; // 0x9D0
	float     slopeBlend; // 0x9D4
	int       animationDone; // 0x9D8
	float     boostPoseWeight; // 0x9DC
	float     animationSpeed; // 0x9E0
	int       poseAnimation; // 0x9E4
	float       animationProgress; // 0x9E8
	float     pathStep; // 0x9EC
	float     pathLookahead; // 0x9F0
	D3DVECTOR drawOffset; // 0x9F4, from PlaceOnPath
	float     sprayWeight; // 0xA00
	float      sprayFrame; // 0xA04
	int       sprayAnimation; // 0xA08
	int       layersDisabled; // 0xA0C
	int       layerAnimation; // 0xA10
	int       layerFramesLeft; // 0xA14
	float      layerFrame; // 0xA18
	float     layerWeight; // 0xA1C
	float     holdLayerWeight; // 0xA20
	float      holdLayerFrame; // 0xA24
	int       actionAnimation; // 0xA28
	int       actionFramesLeft; // 0xA2C
	float      actionFrame; // 0xA30
	float     actionWeight; // 0xA34
	int       carryAnimation; // 0xA38
	float     carryFrame; // 0xA3C
	UINT      region; // 0xA40
	DWORD     modelColour; // 0xA44
	UINT      autoBoostDelay; // 0xA48
	int       lockOnFrames; // 0xA4C
	UINT      sprayHoldFrames; // 0xA50
	int       sprayHeldLong; // 0xA54
	int       autoskateSpraying;       // 0xA58
	int       autoskateNoTag;       // 0xA5C
	UINT      itemDelay; // 0xA60
	int       autoGrindTricks;          // 0xA64
	ComboList * comboList; // 0xA68
	int       comboIndex; // 0xA6C
	float     stickLean; // 0xA70
	UINT      dashCooldown; // 0xA74
	UINT      surfaceFlags; // 0xA78, eSURFACE
	int       slideSlopeAngle; // 0xA7C
	UINT      idleTimer; // 0xA80
	int       angleFromUp; // 0xA84
	int       stickFlicked; // 0xA88
	int       groundObjectId; // 0xA8C
	int       groundObjectHeld;       // 0xA90
	int       hitRecoverFrames; // 0xA94
	float     airTop; // 0xA98
	int       jumpHeld; // 0xA9C
	int       airPhase; // 0xAA0
	int       airState; // 0xAA4
	float     airStartY; // 0xAA8
	int       airFrames; // 0xAAC
	int       airAnim; // 0xAB0, ePLAYERANIMATION
	float     takeoffY;          // 0xAB4
	float      riseStep; // 0xAB8
	float      fallStep; // 0xABC
	int       pitch; // 0xAC0
	int       steepTakeoff;       // 0xAC4
	int       trickIndex; // 0xAC8
	int       unused_0xACC;        // 0xACC
	int       flipPlaying;          // 0xAD0
	UINT      jumpCurveFrames; // 0xAD4
	UINT      phaseFrame; // 0xAD8
	int       airComboOpen;               // 0xADC
	UINT      airComboTimer; // 0xAE0
	UINT      minAirComboTime;       // 0xAE4
	UINT      maxAirComboTime;       // 0xAE8
	int       railOnStage; // 0xAEC
	int       railObjectId; // 0xAF0
	int       railSegment; // 0xAF4
	float      railT; // 0xAF8
	int       railBackwards; // 0xAFC
	int       grindStopFrames;        // 0xB00
	int       skipRailSearch;       // 0xB04
	int       unused_0xB08;           // 0xB08
	float     slopeFactor; // 0xB0C
	int       grindComboSide; // 0xB10
	int       grindComboStep; // 0xB14
	int       verticalGrindUp;    // 0xB18
	D3DVECTOR railNormal; // 0xB1C
	D3DVECTOR railDirection; // 0xB28
	int       railFrontOnly;       // 0xB34
	int       ignoreHalfpipe;      // 0xB38
	int       trickLockout;          // 0xB3C
	UINT      grindComboTimer; // 0xB40
	UINT      trickWindowStart; // 0xB44
	UINT      trickWindowEnd; // 0xB48
	UINT      trickWindowTimeout; // 0xB4C
	UINT      trickBoostFrames; // 0xB50
	float     trickBoostStep; // 0xB54
	int       railFlags; // 0xB58
	GrindPath *             railPath; // 0xB5C, a rail of the stage
	ObjectGrindPathNode *   railObjectPath; // 0xB60, or of an object
	UINT      wallrideTimer; // 0xB64
	int       savedPitch; // 0xB68
	CollisionPlane * lastWallPlane; // 0xB6C
	CollisionPlane wallPlane;       // 0xB70
	float     slopeRatio;   // 0xB90
	int       handplantHeld; // 0xB94
	int       leavingHandplant;      // 0xB98
	int       handplantPhase; // 0xB9C, HANDPLANT_
	UINT      handplantFrames; // 0xBA0
	int       handplantAngleY; // 0xBA4
	int       lastAngleFromUp; // 0xBA8
	int       pipeBackHeading; // 0xBAC
	int       pipeTurnSide;       // 0xBB0, 1 or 2
	float     halfpipeSpeed;   // 0xBB4
	float     halfpipeBaseSpeed;   // 0xBB8
	int       halfpipePushFrame;   // 0xBBC
	float     halfpipeMinRiseSpeed;   // 0xBC0
	D3DVECTOR halfpipeAirVelocity; // 0xBC4
	int       lipHeading;  // 0xBD0
	float     airTurnBlend; // 0xBD4
	int       lipQueryOn;  // 0xBD8
	int       lipOnStage; // 0xBDC
	int       lipObjectId;  // 0xBE0
	int       lipSegment;  // 0xBE4
	float      lipT;  // 0xBE8
	int       lipBackwards; // 0xBEC
	D3DVECTOR lipPoint;  // 0xBF0
	GrindPath * lipPath;  // 0xBFC
	ObjectGrindPathNode * lipObjectPath;  // 0xC00
	int       vsItemPicture; // 0xC04
	int       powerupTimer; // 0xC08
	int       throwCooldown; // 0xC0C
	int       throwPending; // 0xC10
	int       projectileType; // 0xC14, ePROJECTILE
	int       ballMode; // 0xC18, CCarriedBall::THROW_
	int       projectileTarget; // 0xC1C
	int       ballTarget; // 0xC20
	int       throwsBall; // 0xC24
	D3DVECTOR throwDirection; // 0xC28
	int       throwWaitsForAnimation; // 0xC34
	int       throwAnimation; // 0xC38
	UINT      throwTimer; // 0xC3C
	float     opacity; // 0xC40
	BOOL      dead; // 0xC44
	int       ballHoldFrames; // 0xC48
	UINT      comboLevel; // 0xC4C
	int       trickType;       // 0xC50
	int       contactAngle; // 0xC54
	int       respawnTimer; // 0xC58
	int       hitAnimationOver;  // 0xC5C
	int       burnTimer;          // 0xC60
	float     ramSpeed; // 0xC64
	float     dropFrames; // 0xC68
	float     dropFade;       // 0xC6C
	void *    commonSfxFileID; // 0xC70
	void *    playerSfxFileID; // 0xC74
	UINT      grindLoopKind; // 0xC78
	int       grindLoopSound; // 0xC7C
	int       boostLoopSound; // 0xC80
	int       tiredLoopSound; // 0xC84
	int       fallVoice; // 0xC88
	int       slideLoopSound;     // 0xC8C
	PlayerStats * stats; // 0xC90
	UINT      frameCounter; // 0xC94
	eACTID    cameraActID; // 0xC98
	UINT      controllerIndex; // 0xC9C
	int       team; // 0xCA0
	D3DVECTOR position; // 0xCA4
	D3DVECTOR lastPosition; // 0xCB0
	int       angles[3]; // 0xCBC
	int       drawAngles[3];  // 0xCC8
	float     speedForwards; // 0xCD4
	float     maxSkateSpeed; // 0xCD8
	float     verticalSpeed; // 0xCDC
	D3DVECTOR attachPointsWorld[21]; // 0xCE0, by ePLAYERPOINT
	D3DVECTOR upDirection; // 0xDDC, the up axis of ePLAYERPOINT_BODY
	D3DVECTOR moveVector; // 0xDE8
	float     moveLength; // 0xDF4
	float     streakIntensity;       // 0xDF8
	float     groundY; // 0xDFC
	int       wallOnLeft;      // 0xE00
	int       verticalGrind; // 0xE04
	int       grindYaw; // 0xE08
	UINT      talkAngle;  // 0xE0C
	float     backTagFade;       // 0xE10
	float     modelShaderValue1;  // 0xE14
	float     backTagOwner;      // 0xE18
	float     modelShaderValue3;  // 0xE1C
	int       invulnerableTimer; // 0xE20
	int       flashTimer; // 0xE24
	CameraAnim * cameraAnimations[4]; // 0xE28
	int       sprayPlaying; // 0xE38
	int       sprayingTag;          // 0xE3C
	D3DVECTOR graffitiCamPos; // 0xE40
	int       startFlags;       // 0xE4C
	UINT      movementState; // 0xE50
	UINT      animationFlags; // 0xE54, eANIMFLAG
	UINT      cameraMode; // 0xE58
	int       placeCameraBehind;  // 0xE5C
	UINT      boostTimer; // 0xE60
	int       boostTargetPoint; // 0xE64
	int       boostEnded; // 0xE68
	int       currentAnimation; // 0xE6C, ePLAYERANIMATION
	int       facingBackwards; // 0xE70
	int       sliding; // 0xE74
	int       modelVisible; // 0xE78
	Motion * pose; // 0xE7C
	float     animationFrame; // 0xE80
	CollisionPlane groundPlane; // 0xE84, that the player stands on
	CollisionPlane surfacePlane; // 0xEA4
	int       airTrickPlaying;       // 0xEC4
	int       cameraRegionActive; // 0xEC8
	int       cameraRegionMode; // 0xECC
	D3DVECTOR cameraRegionPosition; // 0xED0
	CollisionPlane cameraRegionPlane; // 0xEDC
	float     cameraRegionDuration; // 0xEFC
	TeleporterMember * teleporterMember; // 0xF00
	int       teleported; // 0xF04
	D3DVECTOR teleportCameraPosition; // 0xF08
	BOOL      willPlayVictoryDance; // 0xF14
	int       lookingAround;        // 0xF18
	int       standingIdle;       // 0xF1C
	struct CLayeredModel * models[13];             // 0xF20
	struct CGizaModel * gizaModel;   // 0xF54
	struct CShadowModel * shadowModel;        // 0xF58
	CClothGrid * partObjects[10];       // 0xF5C
	float     lightValue;  // 0xF84
	int       modelIndex; // 0xF88
	UINT      partModels[3]; // 0xF8C, of the face, the left and the right hand, ePLAYERMODEL
	int       stamina; // 0xF98
	int       staminaMax; // 0xF9C
	int       cans; // 0xFA0
	int       cansMax; // 0xFA4
	int       score; // 0xFA8
	int       windowCounter;     // 0xFAC
	int       windowNumber;           // 0xFB0
	int       heldItem; // 0xFB4
	int       unused_0xFB8;     // 0xFB8
	UINT      charID; // 0xFBC, ePLAYERCHARID
	int       lastTagType;          // 0xFC0
	int       rank; // 0xFC4
	int       lap; // 0xFC8
	int       finished; // 0xFCC
	int       finishTime;                           // 0xFD0
	int       lockedOn;       // 0xFD4
	int       lockOnPointId; // 0xFD8
	D3DVECTOR lockonCamPos; // 0xFDC
	int       targeted; // 0xFE8
	int       holdSlots[3]; // 0xFEC
	D3DVECTOR holdPositions[3]; // 0xFF8, of the bones in g_holdBoneIndices
	CSysRacePathManagerMember * racePathMember; // 0x101C
	int       onExcludedTag; // 0x1020
	D3DVECTOR excludedTagPoint; // 0x1024
	int       lastTagKind;     // 0x1030, eTAGTARGET
	float      lastTagStamina;       // 0x1034
	float      lastTagStaminaMax;       // 0x1038
	int       hasBackTag; // 0x103C
	UINT      backTagId; // 0x1040
	float     gStamina; // 0x1044
	int       gStaminaFalling;   // 0x1048
	UINT      comboScore; // 0x104C
	UINT      comboCount; // 0x1050
	UINT      jumpCountDelay; // 0x1054
	int       jumpCount; // 0x1058
	int       grindRun; // 0x105C
	int       grindLongest; // 0x1060
	int       framesGrinded; // 0x1064
	int       boosted; // 0x1068
	UINT      boostDashDone;        // 0x106C
	int       turnCount;       // 0x1070
	UINT      wallrideCount; // 0x1074
	int       verticalGrindRun; // 0x1078
	int       verticalGrindLongest; // 0x107C
	int       framesVerticalGrinded; // 0x1080
	float     distanceTravelledWhileLockedOn; // 0x1084
	int       lockDashed; // 0x1088
	int       lockDashDone;        // 0x108C
	int       wasSliding;       // 0x1090
	int       shuffleDone;        // 0x1094
	int       grindBraked; // 0x1098
	int       grindBrakeDone;        // 0x109C
	int       consecutiveGrindXTricks; // 0x10A0
	int       consecutiveGrindYTricks; // 0x10A4
	int       halfpipeAirCount; // 0x10A8
	float     maxAirSpeed; // 0x10AC
	int       handplantCount;       // 0x10B0
	int       backflipCount;       // 0x10B4
	int       airXTricks; // 0x10B8
	int       airComboXTrickCount; // 0x10BC
	int       airYTricks; // 0x10C0
	int       airComboYTrickCount; // 0x10C4
	BOOL      passedBall; // 0x10C8
	UINT      grindComboCount; // 0x10CC
	int       airTricks; // 0x10D0
	UINT      airComboCount; // 0x10D4
	int       victoryAnimationRequested; // 0x10D8
	D3DVECTOR respawnPosition; // 0x10DC, where the player comes back after drowning or falling
	int       respawnAngles[3]; // 0x10E8
	int       eventAnimation; // 0x10F4
	Motion * eventPose; // 0x10F8
	float     eventFrame; // 0x10FC, of eventPose
	float     transitionSeconds; // 0x1100
	float     transitionWeight; // 0x1104
	int       eventModel0; // 0x1108
	int       eventModel1; // 0x110C
	int       eventModel2; // 0x1110
	struct CModel * replacementModels[3]; // 0x1114, drawn in place of partModels
	int      slopeAngle; // 0x1120
	UINT      dashTimer; // 0x1124
	int       downHeading; // 0x1128
	int       stageAttribute; // 0x112C
	int       inWater; // 0x1130, for the sound of the skates and the trail
	int       waterAttribute; // 0x1134
	D3DVECTOR waterPoint; // 0x1138
	int       grindBraking; // 0x1144
	int       railSide; // 0x1148
	int       wallAttribute; // 0x114C, of the last wall ridden
	int       handplantAngleX; // 0x1150
	int       handplantAngleZ; // 0x1154
	int       handplantDownHeading;   // 0x1158
	UINT      handplantFacing; // 0x115C, the yaw of a handplant, downHeading + 0x8000
	int       halfpipeAirYaws[2]; // 0x1160, the yaw at the start of the jump, and the one to turn to
	BOOL      invincible; // 0x1168
	BOOL      invisible; // 0x116C
	int       ramTimer; // 0x1170
	int       tiredTimer; // 0x1174

	CPlayer(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, struct PlayerSetup * slot);
	virtual ~CPlayer();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned);
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned);
	virtual void DrawListFreezeCam(unsigned);
	virtual void DrawListUncoveredPause(unsigned);

	// PlayerHelpers.cpp
	void  SetModelColour(struct ModelMesh * mesh, DWORD colour);
	// Many of these do not use the player
	int   Pitch(D3DVECTOR * v);
	int   Roll(D3DVECTOR * v);
	int   SlopeAngle(int angle, D3DVECTOR * normal);
	int   AngleFromUp(D3DVECTOR * v);
	int   DownHeading(int * angles);
	void  PathPoint(D3DVECTOR * out, GrindPathNode * points, int index, int count);
	void  PathNormal(D3DVECTOR * out, GrindPathNode * points, int index, int count);
	int   Yaw(D3DVECTOR * v);
	int   Elevation(D3DVECTOR * v);
	BOOL  IsSamePlane(CollisionPlane * a, CollisionPlane * b, D3DVECTOR * points);
	BOOL  AllBehindPlane(CollisionPlane * plane, D3DVECTOR * points, UINT count);
	void  ContactPush(D3DVECTOR * out, struct CollisionContact * contact);
	void  PushOut2(D3DVECTOR * out, struct CollisionContact * contacts);
	void  SumPushes(D3DVECTOR * out, struct CollisionContact * contacts, UINT count);
	void  PushOut3(D3DVECTOR * out, struct CollisionContact * contacts);
	BOOL  FaceAlong(D3DVECTOR * dir, D3DVECTOR * alt, BOOL flipped, BOOL altWhenVertical);
	void  CreateLandingEffect();
	void  SetCameraFade(UINT colour, float step);
	UINT  ParentNodeFlags();
	int   HeadingOnPlane(CollisionPlane * plane);
	BOOL  IsTalkWaitOrTurn();
	BOOL  IsInPlay();
	BOOL  IsAutoskating();
	BOOL  IsPadPlayerAutoskating();
	BOOL  IsComputerPlayer();
	BOOL  IsSkatingToTarget();
	int   PushDirection(D3DVECTOR * from, D3DVECTOR * to);
	int   PushDirectionAtPitch(D3DVECTOR * from, D3DVECTOR * to, int angleX);
	float StickMagnitude();
	UINT  StickAngle();
	UINT  GetButtons();
	void  SmoothStick(int stick, float limit);
	UINT  playerRNG(UINT maxNonInclusive);
	BOOL  IsTurnOverLimit();
	void  FillStickHistory();
	BOOL  IsSlideButtonPressed();
	void  UpdateStickReleased();
	BOOL  IsStickRealigned();
	BOOL  LeanToStick();
	void  subtractCans(UINT count);
	BOOL  cansGreaterOrEqual(int n);
	int   CountHolders();
	void  UseDefaultStats(BOOL defaultStats);
	void  HideTagSizeAndTarget();
	void  resetActionCounters();
	void  SetCansStaminaItem(int cans, int staminaPercent, int item);
	void  SaveStart();
	void  EnterEvent();
	void  SetEventPose(Motion * pose, float blendSeconds, float frame);
	int   HasAnimationFinished();
	void  DrawPlayer(unsigned phase);
	struct CLayeredModel * model(UINT index) { return this->models[index]; }
	BOOL  IsOnHalfpipe();
	void  ResetAtStart(struct PlayerStart * member, BOOL victoryDance);
	void  PlaceAt(D3DVECTOR * position, int * angles, float speed, float stickLean);
	void  PlaceOnPath(D3DVECTOR * base, D3DVECTOR * dir, GrindPathNode * points, int count, int index, float t, BOOL backwards);
	void  MoveOnPath(D3DVECTOR * out, GrindPathNode * points, int count, int * indexPtr, float * tPtr, BOOL backwards, float distance);
	void  PathPointAt(D3DVECTOR * out, D3DVECTOR * from, GrindPathNode * points, int count, int index, float t, BOOL backwards, float distance);

	// PlayerCollision.cpp
	void  FindWater(D3DVECTOR * position, int * angles);
	void  AddStageQuery();
	BOOL  HitStage(D3DVECTOR * position, int * angles, D3DVECTOR * from);
	void  AddGroundStageQuery();
	void  TakeRailSide();
	void  TakeObjectRailSide();
	void  AddStageQueries();
	BOOL  FindRail(D3DVECTOR * point, D3DVECTOR * from, BOOL wantsHandplant);
	BOOL  FindLip(D3DVECTOR * point, D3DVECTOR * from);
	BOOL  FindSideLip(D3DVECTOR * from, D3DVECTOR * point, int * angles);
	BOOL  HitStageDefault(D3DVECTOR * position, int * angles, D3DVECTOR * from);
	void  MapBetweenTriangles(D3DVECTOR * out, D3DVECTOR * a, D3DVECTOR * b, D3DVECTOR * p);
	int   TriangleTurn(D3DVECTOR * a, D3DVECTOR * b, int * angles);
	UINT  DropSteepContacts(struct CollisionContact * contacts, UINT count);
	void  PushOut(D3DVECTOR * out, struct CollisionContact * contacts, UINT count, CollisionPlane * plane);
	void  QueueCylinder();
	UINT  EnemyContactKind();
	BOOL  CylinderTouchesEnemy();
	UINT  PlayerContactKind();
	void  QueueTagLookup();
	int   FindMarkToPaint(struct CSysTagManagerChild * tag);
	void  PlaceBackTag();
	void  FollowTagStamina();
	void  PlayHurtVoice();
	int   SprayAnimation(D3DVECTOR * target);
	void  CreatePaintEffect(D3DVECTOR * position);
	int   FollowTagOutline(int yaw);
	void  UpdateTalkTrigger(int canStart);
	void  SetupSphereQuery();
	int   PlayerContactSide(ColliderResult * contact);
	int   ContactSide(ColliderResult * contact);
	int   rollVsItem();
	void  PlayLockOn();
	void  Bump();
	void  BumpPlayer();
	void  PlayShoutVoice();
	void  PlayBump();
	void  Spray();
	void  playShortOrLongVoice();
	void  PlayLargeTagVoice();
	void  PlayProfKGoodJob();
	void  playSpraySound();
	void  PlayTagFinished();
	int   TakePlayerContact(int * side, float * hitSpeed, float scale);
	UINT  SweepSphere(D3DVECTOR * from, D3DVECTOR * to, D3DVECTOR * ref, struct CollisionContact * contacts, UINT count, UINT mask, float radius);
	UINT  SweepBody(D3DVECTOR * from, D3DVECTOR * to, struct CollisionContact * contacts, UINT count, UINT mask, float radius);
	int   FindRailOrGround(D3DVECTOR * position, int * angles, D3DVECTOR * from, struct CollisionPlane * plane);
	void  FindFreePlace(D3DVECTOR * position, int * angles);
	BOOL  FindRailAhead(D3DVECTOR * point, int * angles, D3DVECTOR * from);
	BOOL  FindSideRail(D3DVECTOR * from, D3DVECTOR * point, int * angles);
	BOOL  LandOnGrindSurface();
	int   MoveAlongLip(D3DVECTOR * out);
	// PlayerMovement.cpp
	int   FindEnemyContact(int * side, float * hitSpeed);
	int   FindSlamContact(int * side, float * hitSpeed);
	int   FindTrainOrFootContact(int * side, float * hitSpeed);
	int   FindBarricadeContact(int * side, float * hitSpeed);
	int   FindExplosionContact(int * side, float * hitSpeed);
	int   FindFireContact(int * side, float * hitSpeed);
	int   FindGunContact(int * side, float * hitSpeed);
	void  TakePickups();
	int   MoveStep(int * push, D3DVECTOR * from);
	int   MoveAirborne(int * push, D3DVECTOR * from);
	int   AdvanceGrind(int * push);
	// What a pickup sounds like
	void  PlayCanPickup();
	void  PlayStaminaPickup();
	void  PlayVsItemPickup();
	void  PlayProfKGotGraffitiSoul();
	void  PlayFlagGet();
	BOOL  IsFacingBackwards();

	// Skating, talking, the end of a mission, and what makes the player come back
	void EnterSkate(int landingKind);
	void UpdateSkateState();
	void DispatchSkateInAir(int push);
	void DispatchSkateOnGround(int push);
	void DispatchSkateOnRail(int push);
	void DispatchSkateOnWall(int push);
	int  UpdateSkateActions(int afterContact);
	int  SkateOffEdge();
	int  SkateStep();
	int  SkateStepAfterContact();
	void ApproachTargetSpeed();
	void StartBraking();
	void UpdateSkate();
	void UpdateSkateFrame();
	void PlayLanding();
	void PlayHeavyLanding();
	void PlaySlideSound();
	void EnterCutscene();
	void victory();
	void die(int animation);
	void lose();
	void talk();
	void EnterTalkWait(int unused);
	void EnterTalkTurn();
	void LoadCharacterFiles(UINT charId);
	void CreateCurves();
	void LoadGrindPathStep();
	int  StartBoostLoop();
	int  Drown();
	int  PitFallToStart();
	int  PitFall();
	void QueueLockOn();
	void TakeLockOn();
	int  StartSlideLoop();
	void PlayThrowVoice();
	void DealDamage(UINT damage, int voice, UINT effectKind, int dropsBall);
	void FreePoses();
	void Blink();
	void UpdatePose();
	void StopLoopSounds();
	void ReleaseCurves();
	// PlayerHits.cpp
	int  MoveWallRide(int * push);
	int  MovePipeAir(int * push, int wantsHandplant);
	int  FindPriorityContact(int * side, float * hitSpeed);
	void UpdateLightHit();
	void DispatchLightHitInAir(int push);
	void DispatchLightHitOnGround(int push);
	void DispatchLightHitOnRail(int push);
	void DispatchLightHitOnWall(int push);
	void GroundCoast();
	void GroundStop();
	void UpdateAirHitFrame();
	void UpdateHeavyHit();
	void DispatchHeavyHitInAir(int push);
	void DispatchHeavyHitOnGround(int push);
	void DispatchHeavyHitOnRail(int push);
	void DispatchHeavyHitOnWall(int push);
	void ApplyFallStep();
	void EnterLightHit();
	void SetJumpSteps(float distance, UINT riseFrames, UINT fallFrames);
	void SetFallStep(float distance, UINT fallFrames);
	void SetPitchFromSlope();
	void UpdateStageFallFrame();
	void UpdateDrown();
	void SkateWhenAnimationDone();
	void UpdatePitToStart();
	void UpdatePit();
	int  ReverseLightHit();
	int  ReverseHitDamaged();
	int  ReverseHeavyHit();
	void PlayProfKDrown();
	void PlayProfKPit();
	void PlayDrownSound();
	int  ReverseHalfHeavyHit();
	int  KnockBackward();
	int  ReverseFromFrontHit();
	int  ReverseFromSideHit();
	int  KnockForward();
	int  BrakeFromRearHit();
	int  BrakeFromRearSideHit();
	int  KnockBackwardInAir();
	int  FallFromFrontHit();
	int  KnockForwardInAir();
	int  FallFromRearHit();
	void dropBall();
	void ThrowHeldBall();
	void PassBall(int controllerIndex, int team);
	void EnterHeavyHit();
	int  CrashLand();
	void ApplyDeceleration();
	void StopFallVoice();
	int  IsFallingBackward();
	// The halfpipe and the air
	int ResolveHalfpipeLanding();
	void UpdateHalfpipeSkateFrame();
	void UpdateHalfpipeSkateState();
	void UpdateAirborneState();
	void DispatchJumpInAir(int push);
	void DispatchJumpOnGround(int push);
	void DispatchJumpOnRail(int push);
	void DispatchJumpOnWall(int push);
	int UseItemWithoutButton();
	int StartWallride();
	void SetJumpCurve(float distance, UINT riseFrames, UINT fallFrames);
	void SetFallCurve(float distance, int riseFrames, UINT fallFrames);
	void SetCurveSpeed();
	void StartLanding();
	void SetTakeoffPitch();
	void AccelerateWhileHeld();
	void TurnToStick();
	int ResolveJumpLanding();
	void UpdateAir();
	void SetUpJump(UINT flags);
	void Jump(int jumpKind);
	void UpdateAirFrame();
	void UpdateIdleFrame();
	void SkateIfVictoryDance();
	void UpdateTalkFrame();
	void UpdateTalkWaitFrame();
	void UpdateTalkWaitState();
	void UpdateTalkTurnFrame();
	void UpdateTalkTurnState();
	void StartHalfpipeSkate(int takeSpeed, int createEffect, int playLanding, float speed);
	void UpdateHalfpipeSkate();
	void ContinueHalfpipeSkate();
	void halfpipeAir();
	void handplant();
	void grind(int unused);
	void UpdateGrindFrame();
	int  useItem(int fromButton);
	void wallride(int unused);
	int NextXTrickAnimation();
	int NextYTrickAnimation();
	void ShowAirTrickPopup(int animation);
	void airScore(int trickType);
	void playLongVoice();
	void playShortVoice();
	void PlayTrickFail();
	void StartFallVoice();
	int NextJumpTrickAnimation();
	struct PlayerStateEntry * GetStateEntry(int animationId);
	int EntryAnimationIndex(int animationId);
	int StartTiredLoop();
	void FollowFallVoice();
	void PlayAnimationVoice();
	int StartGrindLoop(UINT kind);
	void PlaySkateSound(int kind);
	float EntryAnimationFrames(int animationId);
	void PlayPlayerCue(UINT cue);
	// PlayerCombo.cpp
	void UpdateHideTagSizeAndTarget();
	int ThrowBombOrBall(int isBall, int targetId);
	int PlaceMine();
	void ResetComboLevel();
	void ResetComboCount();
	void incrementCombo();
	void IncrementGrindCombo();
	void PlayProfKLongIdle();
	void PlayProfKLowStaminaClip();
	void PlayProfKDamageClip();
	void ShowGrindPopup(int animation, int nameGroup);
	void IncrementGrindScore(UINT trickType);
	void ShowWallridePopup();
	void wallrideHandplantScore();
	void ShowHandplantPopup();
	void EndCombo();
	// The animations and the poses
	Motion * EntryAnimation(int animationId, int ignoreTired);
	UINT GetAnimationFlags(int animationId); // eANIMFLAG
	void PlaySelectVoice();
	void PlayDefeatVoice();
	void PlayInvisibleEnable();
	void PlayInvincibleEnable();
	void PoseTableAnimation();
	void PoseSlopeBlend();
	void PoseSkating();
	void PoseSkatingFast();
	void PoseFirstFrame();
	void PoseBySlope();
	void PoseSlideSlopeUp();
	void PoseSlideSlopeDown();
	void PoseEventMotion();
	void PoseFirstThenFollow();
	void PoseFirstThenFollowSlope();
	void PoseFirstThenFollowLean();
	int IsAnimationOnce(int animationId);
	Motion * EntryAnimationVariant(int animationId, int variant);
	// PlayerHits.cpp
	void GroundPlayerContact(int side, float hitSpeed);
	void AirPlayerContact(int side, float hitSpeed);
	int GrindPlayerContact(int side, float hitSpeed);
	int ResetBoost(int side, float hitSpeed);
	void GrindRammedContact(int side, float hitSpeed);
	int GunContact(int side, float hitSpeed);
	int AirGunContact(int side, float hitSpeed);
	void EnterDrop();
	int ResetBoostToFlatSkate(int side, float hitSpeed);
	void GroundRammedContact(int side, float hitSpeed);
	void AirRammedContact(int side, float hitSpeed);
	void UpdateDrop();
	void UpdateCrawl();
	void UpdateGroundHitFrame();
	void UpdateRise();
	int ReverseRamHitFront();
	int ReverseRamFlinchLeft();
	int ReverseRamFlinchRight();
	int ReverseLightContact();
	int FlinchLeft();
	int FlinchRight();
	int ShoutBump();
	int PassBallKnockBackward();
	int PassBallKnockForward();
	int PassBallReverseHit();
	int PassBallReverseLight();
	int DropBallReverseHalfHeavy();
	int DropBallFlinchLeft();
	int DropBallFlinchRight();
	int DealRamDamage();
	int RamReverseHeavy();
	int RamFlinchLeft();
	int RamFlinchRight();
	int BumpRam();
	int PassBallReverseHeavy();
	int ReverseDropBall();
	int PassBallKnockBackwardInAir();
	int PassBallKnockForwardInAir();
	int ReverseHitDamagedDrop();
	int ReverseLightDrop();
	int HalfSpeedHitRear();
	int HalfSpeedHitSide();
	int StopHitAir();
	int AirHitLeft();
	int AirHitRight();
	BOOL IgnoreHit();
	int TurnTiredKnockBackward();
	int TurnTiredKnockBackwardInAir();
	int GrindTiredKnockBackward();
	int GunHitRandomSide();
	int GunHitLeft();
	int GunHitRight();
	int AirGunHitRandomSide();
	int AirGunHitLeft();
	int AirGunHitRight();
	int SlamContact(int side, float hitSpeed);
	int AirSlamContact(int side, float hitSpeed);
	int ExplosionContact(int side, float hitSpeed);
	int AirExplosionContact(int side, float hitSpeed);
	int GroundEnemyContact(int side, float hitSpeed);
	void LoseSpeed();
	int AirEnemyContact(int side, float hitSpeed);
	int BarricadeContact(int side, float hitSpeed);
	int AirBarricadeContact(int side, float hitSpeed);
	int FireContact(int side, float hitSpeed);
	int GroundRamPush();
	int SlowRamFlinchLeft();
	int SlowRamFlinchRight();
	int AirRamPush();
	int RamPushFlinchLeft();
	int RamPushFlinchRight();
	int SlowRamHitFront();
	int GrindRamPush();
	int LoseSpeedDamage();
	int GroundTiredRamPush();
	int AirTiredRamPush();
	int GrindTiredRamPush();
	// The wallride
	void SetLayerAnimation(int clip, int frameCount);
	void PlayFlinchVoice();
	void PlaySlamVoice();
	void PlayCrashVoice();
	void PlayBurnVoice();
	void RumbleHit();
	void UpdateWallrideState();
	void DispatchWallrideInAir(int push);
	void DispatchWallrideOnGround(int push);
	void DispatchWallrideOnRail(int push);
	void DispatchWallrideOnWall(int push);
	int  LandOnGround();
	int  LeaveWallride();
	int  StartGrind();
	void ClampSpeed();
	void UpdateWallrideFrame();
	int  UpdateWallride();
	int  TickWallride();
	// The grind, the halfpipe and the handplant
	void  UpdateGrindState();
	void  DispatchGrindInAir(int push);
	void  DispatchGrindOnGround(int push);
	void  DispatchGrindOnRail(int push);
	void  DispatchGrindOnWall(int push);
	int   FallOffRail();
	int   BumpOffRail();
	void  UpdateGrindSpeed();
	float SlopeFactor();
	int   UpdateGrind();
	void  SteerDownhill(int turnRate);
	void  ApproachSlopeRatio();
	void  UpdateHalfpipeSpeed();
	void  SaveHandplantAngles();
	void  SetPipeTurnLimit();
	void  SteerHalfpipe();
	void  UpdateHandplantFrame();
	void  UpdateHalfpipeAirState();
	void  DispatchHalfpipeJumpInAir(int push);
	void  DispatchHalfpipeJumpOnGround(int push);
	void  DispatchHalfpipeJumpOnRail(int push);
	void  DispatchHalfpipeJumpOnWall(int push);
	int   StartGrindAtVerticalSpeed();
	void  UpdateHalfpipeAir();
	void  UpdateHandplant();
	void  UpdateHalfpipeAirFrame();
	int   PickComboAnimation();
	int   TurnAroundAnimation();
	int   AdvanceComboAnimation();
	void  PlayGrindTrick();
	void Nop0Arg() { }   // what the state tables hold for a state with nothing to do
	BOOL SkipItem();
};


// The pickups of a mission
struct CPickupList : CActBase {
	Pickup * allocatedPickups; // 0x44
	UINT     count;            // 0x48

	CPickupList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, MissionBinPickupList * pickupList);
	void GetModels();
	virtual ~CPickupList();

	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase)      { DrawListDefault(phase); }
	virtual void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
};

// The view of a mystery tape when it is collected
struct CMysteryTapeCollectView : CDrawBase {
	void * m_lpvMiscFile; // 0x98
	float  animFrame;
	BOOL   soundPlayed;
	DWORD  m_dwTapeID;    // 0xA4

	CMysteryTapeCollectView(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, DWORD dwTapeID);
	virtual ~CMysteryTapeCollectView();

	virtual void Exec0FreezeCam();
	virtual void DrawListFreezeCam(unsigned phase);
};

// A camera: what SampleCameraAnim starts from and what it fills
struct CameraBlock {
	D3DVECTOR position;  // for CDrawBase::cameraPosition
	D3DVECTOR target;    // for CDrawBase::cameraTarget; CPlayDemo starts from the difference to position
	DWORD     roll;  // for CDrawBase::cameraRoll
	DWORD     fov;  // for CDrawBase::cameraFov
	float     nearZ; // 0x20, for SetProjection
	float     farZ;  // 0x24, for SetProjection
	DWORD     unused_0x28[6];
};

// A camera as a data file holds it
struct CameraBlockFile {
	DWORD       unused_0x00;
	DWORD       unused_0x04;
	CameraBlock camera;     // 0x08
};

// The graffiti souls that are there. Each new one gets the next id
struct GraffitiSoulNode {
	GraffitiSoul             soul;
	UINT                     id;       // 0x30
	GraffitiSoulNode     * * prevLink; // 0x34, what points to this node
	GraffitiSoulNode       * next;     // 0x38
};

struct GraffitiSoulList {
	GraffitiSoulNode   * head;
	GraffitiSoulNode * * tail; // the last node's next, or head
	UINT                 counter;

	~GraffitiSoulList() { }
	GraffitiSoulNode * FindNode(UINT id);
	void RemoveObject(UINT id);
	UINT Add(GraffitiSoul * soul);
	void Erase(GraffitiSoulNode * node);
	GraffitiSoulNode * GetHead();
};

// A mystery tape (vtable 0x001CA6C8). It stays until its flag in eFLAGLIST_RIDDLETAPE is set
struct CMysteryTape : CActBase {
	D3DVECTOR           position;
	DWORD               flagIndex; // in eFLAGLIST_RIDDLETAPE
	CModel    * model;
	void              * animation;
	float               animFrame;
	BOOL                notCollected;
	BOOL                inView;
	int                 regionHandle; // for CStageRegions::IsVisible
	float               light;
	float               fade;
	ColliderSphereQuery query;

	CMysteryTape(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, MysteryTapePlacement * param);
	virtual ~CMysteryTape();

	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0FreezeCam()                       { Exec0Default(); }
	virtual void Exec1FreezeCam()                       { Exec1Default(); }
	virtual void DrawListFreezeCam(unsigned phase)      { DrawListDefault(phase); }
	virtual void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
};

// A graffiti soul in the stage (vtable 0x001CA748)
struct CSpawnedGraffitiSoul : CActBase {
	GraffitiSoul        soul;     // 0x44
	int                 regionHandle;
	float               animFrame;
	BOOL                inView;
	float               light;
	UINT                nodeId; // in g_graffitiSoulList
	DWORD               soulId;
	CModel    * model;
	CModel    * secondModel;
	void              * animation;
	DWORD               unused_0x98;
	BOOL                uncollected;
	ColliderSphereQuery query;
	float               fade;

	CSpawnedGraffitiSoul(CActBase * parent, eACTID index, eACTFLAG bitfieldValue, GraffitiSoul * soul);
	virtual ~CSpawnedGraffitiSoul();

	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0FreezeCam()                       { Exec0Default(); }
	virtual void Exec1FreezeCam()                       { Exec1Default(); }
	virtual void DrawListFreezeCam(unsigned phase)      { DrawListDefault(phase); }
	virtual void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#endif
