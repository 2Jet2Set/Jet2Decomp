/* JSRF Decompilation: JSRF/Hud/CPlayerBadges.hpp
CPlayerBadges, the row of up to four badges in a versus game: for each player a coloured plate, the icon of
the character and a number (flags or tags).
*/

#ifndef CPLAYERBADGES_HPP
#define CPLAYERBADGES_HPP

#include "CStaminaGauge.hpp"   // the quad object, the tables of glyphs, g_alphaBlendEnabled
#include "../Stage/CSysTagManager.hpp"   // g_lpTagManager
#include "../Effect/CLensFlare.hpp"   // CModel, LightStack
#include "../SharedTables.hpp"

UINT PlayerFlagCount(UINT playerIndex);
int __fastcall clamp(int x, int min, int max);

#include "../Mission/CRaceMarkers.hpp"
// Where the plates and the icons sit, by badge + 4 * layout
extern const float g_badgePlateOffsets[][3];
extern const float g_badgeIconOffsets[][3];

// One badge
struct PlayerBadge {
	// The teams, each with a colour (kind)
	enum {
		TEAM_NONE,
		TEAM_FIRST,
		TEAM_SECOND
	};

	float           position[6];    // 0x00, of the plate, then of the icon
	DWORD           pad_0x18[3];
	MenuVertex  digits[2][4];   // 0x24, of the number
	CModel * sprite;          // 0xE4, the plate
	CModel * icon;            // 0xE8
	int             portrait;       // 0xEC, -1 for none
	D3DCOLOR        colour;         // 0xF0
	int             number;         // 0xF4, 0 to 99
	int             type;           // 0xF8, eBADGE
	int             kind;           // 0xFC, TEAM_
	UINT            player;         // 0x100, its controller
};

struct CPlayerBadges : CActBase {
	enum {
		PHASE_COUNTS, // the players, until each has a character
		PHASE_MAKES,
		PHASE_FOLLOWS
	};

	CQuadBatch *   quad;           // 0x44
	DWORD           unused_0x48;
	PlayerBadge       badges[4];      // 0x4C
	int             texIndex;       // 0x45C
	int             layout;         // 0x460, row of g_badgePlateOffsets
	DWORD           unused_0x464;
	DWORD           unused_0x468;
	int             phase;          // 0x46C, PHASE_
	DWORD           versusMode;            // eVERSUSGAME: the number is the score or that of the tags
	DWORD           versusPlayerCount;
	DWORD           teamSetup;           // eVERSUSTEAMS
	int             players;        // 0x47C
	float           position[3];    // 0x480
	eACTID          ownerId;        // 0x48C

	CPlayerBadges(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId);
	virtual ~CPlayerBadges();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// number % 10
	int RemainderOfTen(int number);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
};

#endif
