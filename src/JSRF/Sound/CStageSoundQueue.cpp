/* JSRF Decompilation: JSRF/Sound/CStageSoundQueue.cpp
CStageSoundQueue, which plays the sounds of a stage (g_stageSounds) where the stage has them.
*/

#include "CStageSoundQueue.hpp"

// Address: 0x001179F0
// Status: matching
CStageSoundQueue::CStageSoundQueue(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
	memset(&this->unused_0x44, 0, sizeof(CStageSoundQueue) - sizeof(CActBase));
}

// Address: 0x00117A30
// Status: matching
CStageSoundQueue::~CStageSoundQueue() {
	for (int i = 0; g_stageSounds[i].id >= 0; i++) {
		StopSoundOfBank(g_stageSounds[i].id, g_stageSounds[i].index);
	}
}

// Address: 0x00117AB0
// Status: matching
// Plays the queued sounds once there is a camera to hear them from.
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
// Adds a stage sound to the queue. All sounds of the queue are then played, also those that were before.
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
	{ eSFXFILE_SE_STG01_2, 0x20 },
	{ eSFXFILE_SE_STG01_2, 0x21 },
	{ eSFXFILE_SE_STG01_2, 0x22 },
	{ eSFXFILE_SE_STG01_2, 0x23 },
	{ 0xffffffff, 0xffffffff }
};
