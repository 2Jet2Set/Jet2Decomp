/* JSRF Decompilation: JSRF/Sound/CTrtSoundXbox.hpp
CTrtSoundXbox, which plays the sounds that are held in memory, and its record of a sound file.
*/
#ifndef CTRTSOUNDXBOX_HPP
#define CTRTSOUNDXBOX_HPP

#include "../Event/Action.hpp"
#include "../../MUSASHI/SoundParameters.hpp"
#include <xtl.h>

struct SoundBankRecord;

// The sound files, by index in g_pczSoundEffectFilenames; also the banks
enum eSFXFILE {
	eSFXFILE_SYS = 8,
	eSFXFILE_DJK = 9,
	eSFXFILE_P_CMN = 10,
	eSFXFILE_PV_BEAT = 11,
	eSFXFILE_PV_GUM = 12,
	eSFXFILE_PV_CORN = 13,
	eSFXFILE_PV_COMBO = 14,
	eSFXFILE_PV_BOOG = 15,
	eSFXFILE_PV_GARAM = 16,
	eSFXFILE_PV_RHYTH = 17,
	eSFXFILE_PV_CUBE = 18,
	eSFXFILE_PV_YOYO = 19,
	eSFXFILE_PV_SODA = 20,
	eSFXFILE_PV_CLUT = 21,
	eSFXFILE_PV_JAZZ = 22,
	eSFXFILE_PV_P_JAM = 23,
	eSFXFILE_PV_RAPID = 24,
	eSFXFILE_PV_IMMO = 25,
	eSFXFILE_PV_NOISE = 26,
	eSFXFILE_PV_SHOCK = 27,
	eSFXFILE_PV_DOOM = 28,
	eSFXFILE_PV_ZBEAT = 29,
	eSFXFILE_PV_ROBOY = 30,
	eSFXFILE_PV_POTS = 31,
	eSFXFILE_PV_GOUJI = 32,
	eSFXFILE_PV_AKUMU = 33,
	eSFXFILE_E_CMN = 34,
	eSFXFILE_E_POLICE = 35,
	eSFXFILE_E_SEARCH = 36,
	eSFXFILE_E_HAYA_G = 37,
	eSFXFILE_E_HAYA_B = 38,
	eSFXFILE_E_ARMY = 39,
	eSFXFILE_E_CAR = 40,
	eSFXFILE_E_HELI = 41,
	eSFXFILE_E_HARRI = 42,
	eSFXFILE_E_TANK = 43,
	eSFXFILE_E_ROBO = 44,
	eSFXFILE_E_NOISE = 45,
	eSFXFILE_E_FIRE_K = 46,
	eSFXFILE_E_ARM_K = 47,
	eSFXFILE_E_TRAIN = 48,
	eSFXFILE_E_BOSS = 49,
	eSFXFILE_SE_PPLE = 50,
	eSFXFILE_SE_STG01_1 = 51,
	eSFXFILE_SE_STG01_2 = 52,
	eSFXFILE_SE_STG01_3 = 53,
	eSFXFILE_SE_STG01_4 = 54,
	eSFXFILE_SE_STG01_5 = 55,
	eSFXFILE_SE_GRG = 56,
	eSFXFILE_NON = -1
};

// Sounds of eSFXFILE_SYS
enum eSYSSOUND {
	eSYSSOUND_OK,
	eSYSSOUND_SET,        // a choice, a letter or a value is taken
	eSYSSOUND_BACK,
	eSYSSOUND_CURSOR,
	eSYSSOUND_SUCCESS,    // a tag is finished, a player has joined
	eSYSSOUND_FAIL,       // a trick has failed, a cell cannot be picked, no can is left
	eSYSSOUND_CURSOR2 = 8 // mostly sideways, and for a value that changes
};

// Sounds of eSFXFILE_P_CMN, the ones that all players share
enum ePLAYERSOUND {
	ePLAYERSOUND_SKATE         = 1,
	ePLAYERSOUND_SLIDE,
	ePLAYERSOUND_GRINDLOOP,
	ePLAYERSOUND_SLIDELOOP,          // also of the grinds of kind 1
	ePLAYERSOUND_BOOSTLOOP     = 6,
	ePLAYERSOUND_SLOPE         = 8,
	ePLAYERSOUND_SPRAY,
	ePLAYERSOUND_GRINDTRICK,
	ePLAYERSOUND_CANPICKUP,
	ePLAYERSOUND_LANDING       = 14,
	ePLAYERSOUND_HEAVYLANDING,
	ePLAYERSOUND_LOCKON,
	ePLAYERSOUND_BUMP,
	ePLAYERSOUND_VSITEMPICKUP,
	ePLAYERSOUND_INVISIBLE,
	ePLAYERSOUND_INVINCIBLE,
	ePLAYERSOUND_BLAST,              // of a projectile
	ePLAYERSOUND_STAMINAPICKUP,
	ePLAYERSOUND_COLLECT,            // a flag, a graffiti soul or a mystery tape
	ePLAYERSOUND_GRINDLOOP2,
	ePLAYERSOUND_SKATEINWATER  = 26,
	ePLAYERSOUND_DROWN         = 29
};

// Sounds of a player's own file
enum ePLAYERVOICE {
	ePLAYERVOICE_SHORT1    = 1,
	ePLAYERVOICE_SHORT2,
	ePLAYERVOICE_SHORT3,
	ePLAYERVOICE_LONG1,
	ePLAYERVOICE_LONG2,
	ePLAYERVOICE_LONG3,
	ePLAYERVOICE_SHOUT,
	ePLAYERVOICE_ANIMATION,
	ePLAYERVOICE_SELECT,
	ePLAYERVOICE_DEFEAT    = 11,
	ePLAYERVOICE_THROW,
	ePLAYERVOICE_FLINCH    = 14, // this and the five behind the loop: for a hit, by eHITVOICE
	ePLAYERVOICE_TIREDLOOP,
	ePLAYERVOICE_HURT      = 18,
	ePLAYERVOICE_SLAM1,
	ePLAYERVOICE_SLAM2,
	ePLAYERVOICE_CRASH,
	ePLAYERVOICE_BURN,
	ePLAYERVOICE_FALL
};

// The record of a sound file. An array has one element for each sound.
struct WavInfo {
	enum {
		FLAG_NO_PLACES = 1 << 0 // none of the sounds has one
	};

	// fadeEnds: what a sound does when its fade is over
	enum {
		FADE_STOPS = 1,
		FADE_PAUSES
	};

	UINT             id;          // 0x00
	UINT             count;       // 0x04, of the sounds
	UINT             copies;      // 0x08, of each sound; always 1
	UINT             flags;       // 0x0C, FLAG_
	UINT             fading;                      // always 0
	UINT *           dataSizes;    // 0x14
	BYTE * *         formats;    // 0x18, the WAVE file of each sound
	DWORD *          oneShots;           // 0x1C
	int *            loopStarts;    // 0x20, in milliseconds at 22050 Hz
	int *            loopEnds;    // 0x24
	float *          volume;      // 0x28, 0 to 1
	float *          target;      // 0x2C
	float *          step;        // 0x30
	int *            fadeEnds;    // 0x34, FADE_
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
