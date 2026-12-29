/* JSRF Decompilation: JSRF/Sound/CTrtSoundXbox.hpp
CTrtSoundXbox, which plays the sounds that are held in memory, and its record of a sound file.
*/
#ifndef CTRTSOUNDXBOX_HPP
#define CTRTSOUNDXBOX_HPP

#include "../Event/Action.hpp"
#include "../../MUSASHI/SoundParameters.hpp"
#include <xtl.h>

struct SoundBankRecord;

// The record of a sound file. An array has one element for each sound.
struct WavInfo {
	UINT             id;          // 0x00
	UINT             count;       // 0x04, of the sounds
	UINT             copies;      // 0x08, of each sound; always 1
	UINT             flags;       // 0x0C, 1: none of the sounds has a place
	UINT             fading;                      // always 0
	UINT *           dataSizes;    // 0x14
	BYTE * *         formats;    // 0x18, the WAVE file of each sound
	DWORD *          oneShots;           // 0x1C
	int *            loopStarts;    // 0x20, in milliseconds at 22050 Hz
	int *            loopEnds;    // 0x24
	float *          volume;      // 0x28, 0 to 1
	float *          target;      // 0x2C
	float *          step;        // 0x30
	int *            fadeEnds;    // 0x34, at the target: 1 stops, 2 is paused
	SoundBankRecord * entries;     // 0x38

	WavInfo(UINT id, void * fileBuf, UINT copies);
	~WavInfo();
};

// Plays the sounds in memory
struct CTrtSoundXbox : CActBase {
	UINT              unused_0x44;
	UINT              effectsLocReverb;
	UINT              effectsLocCrosstalk;
	IUnknown *        managers[400];           // 0x50, by bank
	BYTE              pad_0x690[0x69C - 0x690];
	UINT              execCount;               // 0x69C
	DSCAPS            caps;     // 0x6A0
	UINT              enabled;                     // always 1
	BYTE              pad_0x6B4[0x3EB4 - 0x6B4];
	UINT              menuOpen;              // a menu is open; UpdateDevice clears it in each frame
	float             volume;                  // 0x3EB8, the setting for the sound effects
	D3DVECTOR         listener;                // 0x3EBC, where the listener is
	Listener3DBlock   listener3D;              // 0x3EC8, the same with the direction
	BYTE              pad_0x3F08[0x3F14 - 0x3F08];
	int               sewerReverb;             // 0x3F14, 1 in the sewers, -1 it is to be set again
	UINT              wavInfoArrCount;         // 0x3F18
	WavInfo *         wavInfoArrs[256];        // 0x3F1C

	CTrtSoundXbox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CTrtSoundXbox();
	void Exec0Default();
	void Exec0Event();
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	// The place of the record of a bank in wavInfoArrs, or -1
	inline int FindWavInfo(UINT id) {
		for (UINT i = 0; i < this->wavInfoArrCount; i++) {
			if (this->wavInfoArrs[i]->id == id) {
				return i;
			}
		}
		return -1;
	}

	BOOL IsBankSoundPlaying(UINT id, UINT index);
	BOOL StopBankSound(UINT id, UINT index);
	void SetListenerFromCamera();
	void SetListenerFromEvent();
	void SwitchReverb();
	UINT FindFreeCopy(UINT id, UINT index);
	void FadeVolumes();
	void UpdateDevice();
	BOOL ReleaseWavInfo(UINT id, int copy);
	void SetPosition3D(UINT id, UINT index, D3DVECTOR * position, int bank);
	BOOL PlaceSound(int handle, D3DVECTOR * position);
	void CreateBankSounds(int bank);
	UINT StartSoundCopy(UINT id, UINT index, int copy, D3DVECTOR * position, int bank);
	int  PlaySound(UINT id, UINT soundID, D3DVECTOR * position);
	UINT AddWavInfo(UINT id, void * fileBuf);
};

#endif
