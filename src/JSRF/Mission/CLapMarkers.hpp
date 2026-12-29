/* JSRF Decompilation: JSRF/Mission/CLapMarkers.hpp
CLapMarkers (vtable 0x001D2120), the row of up to four markers that shows how far each player has got in a
race of several laps. CRaceMarkers is the later form of it, with an array of markers and the progress of one
lap.
*/

#ifndef CLAPMARKERS_HPP
#define CLAPMARKERS_HPP

#include "CRaceMarkers.hpp"   // CMission, CPlayerInput, CPlayer, g_charPortraitIds, g_charIconIds

// Limits x to min..max
int __fastcall clamp(int x, int min, int max);

#include "MissionStats.hpp"
void FillPauseSummary(struct MissionStats * out);

struct CLapMarkers : CActBase {
	CModel * sprites[4];       // 0x44, FileGet(eFILETYPE_SPRNORM, 0, 1, 0x88 + kind - 1), the plate
	CModel *       icons[4];         // 0x54, FileGet(eFILETYPE_CHARICON, ...)
	Motion * animations[4];  // 0x64, FileGet(eFILETYPE_SPRNORM, 0, 2, n): of the plate
	void *           iconAnims[4];   // 0x74, FileGet(eFILETYPE_SPRNORM, 0, 2, n): of the icon
	float            progress[4];    // 0x84, how far the player has got, 0 to 1
	D3DCOLOR         colours[4];     // 0x94
	CModel * frame;            // 0xA4, FileGet(eFILETYPE_SPRNORM, 0, 1, 0x8F)
	DWORD            unused_0xA8;
	float            position[3];    // 0xAC, (-32, 24, 1220)
	UINT             laps;           // 0xB8, the laps of the race (3 when the mission has none)
	int              kinds[4];       // 0xBC, 0 none, 1-6: which plate
	int              slots[4];       // 0xCC, 1 and 2 tint the plate
	int              portraits[4];   // 0xDC, of the characters
	UINT             players[4];     // 0xEC, the controller index of the player
	int              layout;         // 0xFC, 0 or 1: which animations
	eACTID           ownerId;        // 0x100
	float            yOffset;        // 0x104
	int              phase;          // 0x108, 0 counts the players, 1 makes the markers, 2 follows the progress
	DWORD            versusMode;            // eVERSUSGAME
	DWORD            versusPlayerCount;
	DWORD            teamSetup;           // eVERSUSTEAMS
	UINT             playerCount;    // 0x118, number of markers to show
	float            raceLength;     // 0x11C, the length of the lap times the laps

	CLapMarkers(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CLapMarkers();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// The markers run in the other states too
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif
