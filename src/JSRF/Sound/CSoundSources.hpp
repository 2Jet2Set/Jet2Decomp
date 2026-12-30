/* JSRF Decompilation: JSRF/Sound/CSoundSources.hpp
The sound sources of a stage. The objects of the stage add them, and the nearest one plays on the effect
stream of CTrtADXStreamManagerXbox.
*/

#ifndef MISSIONMANAGERCHILD_0XEA_HPP
#define MISSIONMANAGERCHILD_0XEA_HPP

#include "../Event/Action.hpp"

struct SoundSource {
	D3DVECTOR position;
	float     nearDistance; // 0x0C, full volume up to here
	float     farDistance;  // 0x10, silent from here
	int       soundId;      // 0x14, id in g_soundEffectMapping
};

// Plays the nearest source (vtable 0x1D7778)
struct CSoundSources : CActBase {
	DWORD           unused_0x44;
	SoundSource sources[30];    // 0x48
	float           distances[30];  // 0x318
	UINT            order[30];      // 0x390, the sources from the nearest on
	UINT            count;          // 0x408
	int             playingId;      // 0x40C, -1 none

	CSoundSources(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CSoundSources();
	virtual void Exec0Default();
	virtual void Exec0Event();
	// the other states of the game stop the sound
	void Exec0CoveredPause()   { Exec0Event(); }
	void Exec0FreezeCam()      { Exec0Event(); }
	void Exec0UncoveredPause() { Exec0Event(); }

	void AddSource(int entry, D3DVECTOR * place, float nearDistance, float farDistance);
	void QuickSortDistances(int descending, int lo, int hi);
	int  SortSourcesByDistance();
};

void AddSoundSource(int entry, D3DVECTOR * place, float nearDistance, float farDistance);
void ClearSoundSources();

#endif
