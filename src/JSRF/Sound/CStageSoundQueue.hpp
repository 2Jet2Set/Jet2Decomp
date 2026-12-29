/* JSRF Decompilation: JSRF/Sound/CStageSoundQueue.hpp
CStageSoundQueue, which plays the sounds of a stage (g_stageSounds) where the stage has them.
*/

#ifndef CSTAGESOUNDQUEUE_HPP
#define CSTAGESOUNDQUEUE_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "TrtSoundXbox.hpp"
#include <xtl.h>

// A sound of the stage: its bank and its number there
struct BankSound {
	int  id;
	UINT index;
};
extern BankSound g_stageSounds[];
BOOL StopSoundOfBank(UINT id, UINT index);

int __cdecl playSound(UINT bank, UINT soundID, D3DVECTOR * position);

struct QueuedSound {
	UINT      sound;
	D3DVECTOR position;
};

struct CStageSoundQueue : CActBase {
	UINT          unused_0x44;
	UINT          played;      // 0x48, all sounds have been started
	UINT          count;       // 0x4C, up to 32
	QueuedSound sounds[32]; // 0x50

	CStageSoundQueue(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CStageSoundQueue();
	virtual void Exec0Default();
};

void __cdecl QueueStageSound(UINT sound, D3DVECTOR * position);

#endif
