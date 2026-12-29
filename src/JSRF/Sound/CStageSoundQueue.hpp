/* JSRF Decompilation: JSRF/Sound/CStageSoundQueue.hpp
Types of the object that ends at 0x00117B9F: the queue of positioned stage sounds of
the mission manager child 0xE9. The object starts at its constructor (0x001179F0), followed by the
destructor (0x00117A30).

CStageSoundQueue::Exec0Default and the scalar deleting destructor (0x00117B80) are
called with ecx = the action, so they are members.
*/

#ifndef CSTAGESOUNDQUEUE_HPP
#define CSTAGESOUNDQUEUE_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "TrtSoundXbox.hpp"
#include <xtl.h>

// A pair of a bank id and a sound id: the stage sounds
struct BankSound {
	int  id;
	UINT index;
};
extern BankSound g_stageSounds[];
BOOL StopSoundOfBank(UINT id, UINT index);

int __cdecl playSound(UINT bank, UINT soundID, D3DVECTOR * position);

// One queued sound: its index in g_stageSounds and the place it is played at
struct QueuedSound {
	UINT      sound;
	D3DVECTOR position;
};

struct CStageSoundQueue : CActBase {
	UINT          unused_0x44;
	UINT          played;      // 0x48, the queue has been played
	UINT          count;       // 0x4C, entries used (at most 32)
	QueuedSound sounds[32]; // 0x50

	CStageSoundQueue(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag); // 0x001179F0
	virtual ~CStageSoundQueue(); // 0x00117A30
	virtual void Exec0Default();   // 0x00117AB0
};

void __cdecl QueueStageSound(UINT sound, D3DVECTOR * position);

#endif
