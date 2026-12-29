/* JSRF Decompilation: JSRF/Sound/CStageSoundQueue.cpp
Object 0x001179F0-0x00117B9F: the mission manager child 0xE9: its constructor
(0x001179F0) and destructor (0x00117A30), then the player of its queue of positioned stage sounds, the function that
adds a sound, and its scalar deleting destructor.
*/

#include "CStageSoundQueue.hpp"

// Address: 0x001179F0
// Status: matching
CStageSoundQueue::CStageSoundQueue(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
	memset(&this->unused_0x44, 0, sizeof(CStageSoundQueue) - sizeof(CActBase));
}

// Address: 0x00117A30
// Status: matching
// Stops the sounds listed in g_stageSounds (ended by a negative id).
CStageSoundQueue::~CStageSoundQueue() {
	for (int i = 0; g_stageSounds[i].id >= 0; i++) {
		StopSoundOfBank(g_stageSounds[i].id, g_stageSounds[i].index);
	}
}

// Address: 0x00117AB0
// Status: matching
// Plays the queued sounds once the player camera exists.
void CStageSoundQueue::Exec0Default() {
	CActBase * camera = g_lpActMan->GetAction(eACTID_PLAYERCAMERA_MIN);
	if (camera != NULL && this->played == 0) {
		for (UINT i = 0; i < this->count; i++) {
			BankSound * pair = &g_stageSounds[this->sounds[i].sound];
			playSound(pair->id, pair->index, &this->sounds[i].position);
		}
		this->played = 1;
	}
}

// Address: 0x00117B20
// Status: matching
// Adds a stage sound and the place it is played at to the queue of the action 0xE9,
// and clears the played flag.
void __cdecl QueueStageSound(UINT sound, D3DVECTOR * position) {
	CStageSoundQueue * manager = (CStageSoundQueue *)g_lpActMan->GetAction(eACTID_STAGESOUNDQUEUE);
	if (manager != NULL && manager->count < 32) {
		manager->played = 0;
		manager->sounds[manager->count].sound = sound;
		manager->sounds[manager->count].position = *position;
		manager->count++;
	}
}

// Address: 0x00117B80
// Status: matching
// CStageSoundQueue::`scalar_deleting_destructor', generated with the vtable.


// Address: 0x002227A8
BankSound g_stageSounds[5] = {
	{ 0x34, 0x20 },
	{ 0x34, 0x21 },
	{ 0x34, 0x22 },
	{ 0x34, 0x23 },
	{ 0xffffffff, 0xffffffff }
};
