/* JSRF Decompilation: JSRF/Mission/CRaceMarkers.hpp
CRaceMarkers (vtable 0x001D20E0), the row of up to four markers that shows how far each player has got in the
lap of a race: a plate in the player's colour and the icon of the character.
*/

#ifndef CRACEMARKERS_HPP
#define CRACEMARKERS_HPP

#include "../Hud/CCaption.hpp"   // CModel, Motion, FileGet, the matrix functions
#include "RacePathManager.hpp"   // g_RacePathManager, CSysRacePathManagerMember

#include "CMission.hpp"   // CMission, MissionBin
#include "../Player/CPlayer.hpp"   // CPlayer, CPlayerInput (the player state)
#include "../SharedTables.hpp"

#include "../Player/CCarriedBall.hpp"
// Whose plate a badge or a marker is, by the number of the player: each has a colour of its own
enum eBADGE {
	eBADGE_NONE,
	eBADGE_PLAYER1,
	eBADGE_PLAYER2,
	eBADGE_PLAYER3,
	eBADGE_PLAYER4,
	eBADGE_COMPUTER1, // a player without a pad
	eBADGE_COMPUTER2,
	eBADGE_RIVAL      // the three others in the story's game of flags
};

// One marker
struct RaceMarker {
	CModel * sprite;        // 0x00, the plate
	CModel *       icon;          // 0x04
	Motion * animation;   // 0x08, of the plate
	void *           iconAnim;    // 0x0C, of the icon
	D3DCOLOR         colour;      // 0x10
	int              kind;        // 0x14, eBADGE
	int              team;        // 0x18, 1 or 2, they tint the plate; 0 without teams
	int              portrait;    // 0x1C, of the character, -1 for none
	UINT             player;      // 0x20, the slot of the player
	float            progress;    // 0x24, 0 to 1, the section of the path over their number
};

struct CRaceMarkers : CActBase {
	enum {
		PHASE_COUNTS, // the players, until each has a character
		PHASE_MAKES,
		PHASE_FOLLOWS
	};

	RaceMarker   markers[4];     // 0x44
	CModel * frameA;           // 0xE4, drawn first
	CModel * frameB;           // 0xE8, drawn last
	D3DVECTOR        position;       // 0xEC, (-32, 24, 1220)
	int              phase;          // 0xF8, 0 counts the players, 1 makes the markers, 2 follows the progress
	int              layout;         // 0xFC, 0 or 1: the kind of animations
	eACTID           ownerId;        // 0x100
	float            yOffset;        // 0x104
	DWORD            unused_0x108;
	DWORD            versusMode;            // eVERSUSGAME
	DWORD            versusPlayerCount;
	DWORD            teamSetup;           // eVERSUSTEAMS
	int              players;        // 0x118, the number of markers
	float            carrierProgress; // 0x11C, of the player with the ball, -1 for none
	int              carrierPlayer;  // 0x120, -1 for none
	int              carrierTeam;    // 0x124, -1 for none

	CRaceMarkers(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CRaceMarkers();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif
