/* JSRF Decompilation: JSRF/Mission/MissionPlayerState.hpp
MissionPlayerState, what the mission objects share: the player's last positions, the lists of the objects and
the sounds they ask for. The game's one is g_missionPlayer.
*/

#ifndef MISSIONPLAYERSTATE_HPP
#define MISSIONPLAYERSTATE_HPP

#include "../Player/CPlayer.hpp" // CPlayer
#include "../Effect/CLensFlare.hpp" // CModel
#include "../Player/PlayerHelpers.hpp" // vDist, IsSoundPlaying, SetSoundPosition3D
#include "../Stage/GraphSearch.hpp" // GraphSearch
#include "../Player/CPeopleShared.hpp" // LightStack
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

// A sound that was asked for in this frame. Of several requests for it the nearest is played (PlayRequests).
struct SoundRequest {
	int       sound;    // 0x00
	union {
		UINT  handle;   // 0x04, group << 16 | sound id, 0 for a sound already playing
		WORD  halves[2]; // 0x04
	};
	D3DVECTOR position; // 0x08
	float     distance; // 0x14, from the player
};

// A node of the list of the mission objects of a kind
struct CMissionObject;
struct MissionObjectNode {
	CMissionObject *     object; // 0x00
	MissionObjectNode * next;    // 0x04
};

struct MissionPlayerState {
	int            playerBox;       // 0x00, the box of the graph that the player is in, -1 for none
	MissionObjectNode * lists[0x1d]; // 0x04, by eMISSIONOBJECTKIND
	FRNG *         random;         // 0x78
	D3DVECTOR      playerPosition;       // 0x7C
	D3DVECTOR      prevPosition;       // 0x88, a frame before
	D3DVECTOR      olderPosition;       // two frames before
	D3DVECTOR      olderPositionCopy;       // the same as olderPosition
	UINT           playerMovement;       // MovementState
	UINT           prevMovement;       // the one before
	float          playerSpeed;       // forwards
	D3DVECTOR      moveVector;
	float          moveLength;
	int            lightAngle;     // 0xC8, the heading of the light
	void *         tagModel;       // 0xCC, a CModel, the mark on what can be tagged
	Motion *        tagMotion;
	float          tagFrame;
	SoundRequest entries[0x40];  // 0xD8
	UINT           entryCount;      // 0x6D8

	MissionPlayerState();
	~MissionPlayerState();
	void SetLightAngle();
	void Exec1();                                                               // does nothing
	void PlayRequests();
	UINT GetSoundRequest(int sound);
	void UpdateFromPlayer();
	UINT RequestSound(UINT group, UINT soundID, D3DVECTOR * position);
	void MoveRequest(int sound, D3DVECTOR * position);
};

extern MissionPlayerState * g_missionPlayer;
extern GraphSearch * g_graphSearch;

// The first copy of a sound that is not playing, or the first of all; group << 16 | id
UINT FindFreeSoundCopy(UINT id, UINT index);

#endif
