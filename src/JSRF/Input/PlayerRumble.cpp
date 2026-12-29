/* JSRF Decompilation: JSRF/Input/PlayerRumble.cpp
The object after PlayerStateTables: the order the compiler emits PlayerStateTables in ends there.
*/

#include "../Player/PlayerStateTables.hpp"
#include "../Sound/TrtSoundXbox.hpp"

#define ABS(x) ((x) < 0 ? -(x) : (x))

// Starts the rumble pattern 0 of the controller of the player (called by DealDamage).
// Address: 0x000A1C20
// Status: matching
void CPlayer::RumbleHit() {
	CPlayerInput * state = (CPlayerInput *)getParentAction();
	if (state->controller != -1) {
		g_rumble.Start(g_padIndices[state->controller], 0, NULL);
	}
}

// Address: 0x000A1C50
// Status: matching
int CPlayer::StartTiredLoop() {
	return playSound((UINT)this->playerSfxFileID, 15, &this->position);
}

// Address: 0x000A1C70
// Status: matching
void CPlayer::StartFallVoice() {
	if (this->fallVoice < 0) {
		this->fallVoice = playSound((UINT)this->playerSfxFileID, 0x17, &this->position);
	}
}

// Moves the voice of the fall with the player while it plays and drops the handle when it ends.
// Address: 0x000A1CA0
// Status: matching
void CPlayer::FollowFallVoice() {
	if (this->fallVoice >= 0) {
		if (IsSoundPlaying(this->fallVoice)) {
			SetSoundPosition3D(this->fallVoice, &this->position);
			return;
		}
		StopSound(this->fallVoice);
		this->fallVoice = -1;
	}
}
