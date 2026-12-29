/* JSRF Decompilation: JSRF/Sound/CSoundSources.cpp
CSoundSources, which plays the nearest of a stage's sound sources.
*/

#include <string.h>
#include "MusicAndVoiceLines.hpp"

// Address: 0x001174D0
// Status: matching
CSoundSources::CSoundSources(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
	memset(&this->unused_0x44, 0, sizeof(CSoundSources) - sizeof(CActBase));
	this->playingId = -1;
}

// Address: 0x00117510
// Status: matching
CSoundSources::~CSoundSources() {
	StopEffectStream();
}

// Address: 0x00117820
// Status: matching
// Puts the sources in the order of their distance from the camera; 0 without a camera.
int CSoundSources::SortSourcesByDistance() {
	CActBase * camera = g_lpActMan->GetAction(eACTID_PLAYERCAMERA_MIN);
	if (camera == NULL) {
		return 0;
	}
	UINT n = 0;
	for (UINT i = 0; i < this->count; i++) {
		float distance = vDist(&this->sources[i].position, (D3DVECTOR *)((CDrawBase *)camera)->cameraPosition);
		// n is i, but indexed by i it compiles differently
		this->distances[n] = distance;
		this->order[n] = i;
		n++;
	}
	if (n > 1) {
		this->QuickSortDistances(0, 0, n - 1);
	}
	return 1;
}

// Address: 0x001178B0
// Status: matching
// Plays the nearest source, the louder the nearer. Stops it while the clear screen or the end menu of a
// mission is up (the parts 18 and 19 of the mission window).
void CSoundSources::Exec0Default() {
	CActBase * camera = g_lpActMan->GetAction(eACTID_PLAYERCAMERA_MIN);
	if (camera != NULL && this->count != 0) {
		BOOL menu = FALSE;
		eACTID id;
		for (id = eACTID_MISSIONWINDOWPART18_MIN; (UINT)id <= 0x11F6; id = (eACTID)(id + 1)) {
			if (g_lpActMan->GetAction(id) != NULL) {
				menu = TRUE;
				break;
			}
		}
		if (!menu) {
			for (id = eACTID_MISSIONWINDOWPART19_MIN; (UINT)id <= 0x1207; id = (eACTID)(id + 1)) {
				if (g_lpActMan->GetAction(id) != NULL) {
					menu = TRUE;
					break;
				}
			}
		}
		if (menu) {
			StopEffectStream();
			this->playingId = -1;
		} else if (this->SortSourcesByDistance()) {
			float distance = this->distances[0];
			SoundSource * source = &this->sources[this->order[0]];
			float volume;
			if (distance <= source->nearDistance) {
				volume = 1.0f;
			} else if (distance >= source->farDistance) {
				volume = 0.0f;
			} else {
				float t = 1.0f - (source->farDistance - distance) / (source->farDistance - source->nearDistance);
				volume = 1.0f - t * t;
			}
			volume = volume * 0.8f;
			SetEffectVolume(volume);
			if (volume > 0.0f) {
				PlayStreamEffect(source->soundId);
				this->playingId = source->soundId;
			} else {
				StopEffectStream();
				this->playingId = -1;
			}
		}
	}
}

// Address: 0x00117560
// Status: matching
// Adds a source, up to 30. Of the entry only the sound is taken; its own distances are not used.
void CSoundSources::AddSource(int entry, D3DVECTOR * place, float nearDistance, float farDistance) {
	if (this->count < 30) {
		this->sources[this->count].soundId = g_sourceSounds[entry].soundId;
		D3DVECTOR * position = &this->sources[this->count].position;
		position->x = place->x;
		position->y = place->y;
		position->z = place->z;
		this->sources[this->count].nearDistance = nearDistance;
		this->sources[this->count].farDistance = farDistance;
		this->count++;
	}
}

// Address: 0x001175E0
// Status: matching
// Quicksort of the distances from lo to hi; the numbers in `order` move with them.
void CSoundSources::QuickSortDistances(int descending, int lo, int hi) {
	float pivot = (this->distances[lo] + this->distances[hi]) * 0.5f;
	int i = lo;
	int j = hi;
	if (lo < hi) {
		do {
			if (descending == 0) {
				while (this->distances[i] < pivot) {
					i++;
				}
				while (this->distances[j] > pivot) {
					j--;
				}
			} else {
				while (this->distances[i] > pivot) {
					i++;
				}
				while (this->distances[j] < pivot) {
					j--;
				}
			}
			if (i >= j) {
				break;
			}
			float distance = this->distances[i];
			UINT number = this->order[i];
			this->distances[i] = this->distances[j];
			this->order[i] = this->order[j];
			this->distances[j] = distance;
			this->order[j] = number;
			i++;
			j--;
			if (i == j) {
				j++;
			}
		} while (i < j);
	}
	if (lo < i - 1) {
		this->QuickSortDistances(descending, lo, i - 1);
	}
	if (hi > j + 1) {
		this->QuickSortDistances(descending, j + 1, hi);
	}
}

// Address: 0x00117750
// Status: matching
void CSoundSources::Exec0Event() {
	StopEffectStream();
	this->playingId = -1;
}

// Address: 0x00117770
// Status: matching
// The distances are given in units of 10.
void AddSoundSource(int entry, D3DVECTOR * place, float nearDistance, float farDistance) {
	CSoundSources * child = (CSoundSources *)g_lpActMan->GetAction(eACTID_SOUNDSOURCES);
	if (child != NULL) {
		child->AddSource(entry, place, nearDistance * 10.0f, farDistance * 10.0f);
	}
}

// Address: 0x001177C0
// Status: matching
void ClearSoundSources() {
	CSoundSources * child = (CSoundSources *)g_lpActMan->GetAction(eACTID_SOUNDSOURCES);
	if (child != NULL) {
		StopEffectStream();
		child->count = 0;
		memset(child->sources, 0, sizeof child->sources);
		child->playingId = -1;
	}
}

// Address: 0x00117800
// Status: matching
// CSoundSources::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x002226E8
SourceSound g_sourceSounds[16] = {
	{ 0, 300.0f, 1000.0f },
	{ 1, 300.0f, 1000.0f },
	{ 2, 300.0f, 1000.0f },
	{ 3, 300.0f, 1000.0f },
	{ 4, 300.0f, 1000.0f },
	{ 5, 300.0f, 1000.0f },
	{ 6, 300.0f, 1000.0f },
	{ 7, 300.0f, 1000.0f },
	{ 8, 300.0f, 1000.0f },
	{ 9, 300.0f, 1000.0f },
	{ 0xa, 300.0f, 1000.0f },
	{ 0xb, 300.0f, 1000.0f },
	{ 0xc, 300.0f, 1000.0f },
	{ 0xd, 300.0f, 1000.0f },
	{ 0xe, 300.0f, 1000.0f },
	{ 0xf, 300.0f, 1000.0f }
};
