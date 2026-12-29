/* JSRF Decompilation: JSRF/Mission/CLapMarkers.hpp
CLapMarkers (vtable 0x001D2120), the row of up to four markers that shows how far each player has got in a
race of several laps. CRaceMarkers is the later form of it, with an array of markers and the progress of one
lap.
*/

#ifndef CLAPMARKERS_HPP
#define CLAPMARKERS_HPP

#include "CRaceMarkers.hpp"   // CMission, CPlayerInput, CPlayer, g_charPortraitIds, g_charIconIds

int __fastcall clamp(int x, int min, int max);

#include "MissionStats.hpp"
void FillPauseSummary(struct MissionStats * out);

struct CLapMarkers : CActBase {
	enum {
		PHASE_COUNTS, // the players, until each has a character
		PHASE_MAKES,
		PHASE_FOLLOWS
	};

	CModel * sprites[4];       // 0x44, the plate
	CModel *       icons[4];         // 0x54
	Motion * animations[4];  // 0x64, of the plate
	void *           iconAnims[4];   // 0x74, of the icon
	float            progress[4];    // 0x84, how far the player has got, 0 to 1
	D3DCOLOR         colours[4];     // 0x94
	CModel * frame;            // 0xA4
	DWORD            unused_0xA8;
	float            position[3];    // 0xAC, (-32, 24, 1220)
	UINT             laps;           // 0xB8, 3 when the mission has none
	int              kinds[4];       // 0xBC, eBADGE
	int              slots[4];       // 0xCC, 1 and 2 tint the plate
	int              portraits[4];   // 0xDC, of the characters
	UINT             players[4];     // 0xEC, the slot of the player
	int              layout;         // 0xFC, 0 or 1: the kind of animations
	eACTID           ownerId;        // 0x100
	float            yOffset;        // 0x104
	int              phase;          // 0x108, 0 counts the players, 1 makes the markers, 2 follows the progress
	DWORD            versusMode;            // eVERSUSGAME
	DWORD            versusPlayerCount;
	DWORD            teamSetup;           // eVERSUSTEAMS
	UINT             playerCount;    // 0x118, the number of markers
	float            raceLength;     // 0x11C, the length of a lap times the laps

	CLapMarkers(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CLapMarkers();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif
