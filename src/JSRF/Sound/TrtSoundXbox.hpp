/* JSRF Decompilation: JSRF/Sound/TrtSoundXbox.hpp
The sound files, their tables, and the functions by which the game plays their sounds; the manager is in
CTrtSoundXbox.hpp.
*/

#ifndef TRTSOUNDXBOX_HPP
#define TRTSOUNDXBOX_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include <xtl.h>
#include "../../MUSASHI/MMath.hpp"

// What is known of a sound besides its file
struct SoundBankRecord {
	DWORD oneShot;          // 0: it loops
	DWORD flags;      // 0x04, 1 not in a menu or a demo, 2 not in the character select, 0x10000 without a place
	float unused_0x08;
	float minDistance;   // 0x0C, full volume up to here
	float range;      // 0x10, in units of 10; beyond it the sound does not start
};
extern SoundBankRecord * g_bankRecordTables[57];
extern SoundBankRecord * g_highBankRecords;
extern UINT g_bank10AltSoundIds[2][4];   // for the sounds 3 and 4 of p_cmn, by player
extern char * g_soundEffectDir;

#include "../../MUSASHI/ISoundSystem.hpp"
extern ISoundSystem * g_soundSystem;
int __stdcall LoadEffectsImage(DWORD * soundSystem, char * fpath, UINT * location);

#include "../../MUSASHI/SoundCreationEntry.hpp"
extern const struct tWAVEFORMATEX g_pcmStereo22050_16;   // 2 channels, 22050 Hz, 16 bits

#include "../../MUSASHI/SoundParameters.hpp"


#include "CTrtSoundXbox.hpp"

extern char g_soundEffectFilepathBuf[];
extern char * g_pczSoundEffectFilenames[2][57];   // the Japanese ones are the second row
char * makeSoundEffectFilepath(int id);
BOOL   StopSoundOfBank(UINT id, UINT index);
BOOL   StopSound(int handle);
BOOL   IsSoundPlaying(int handle);
BOOL   IsSoundOfBankPlaying(UINT id, UINT index);
BOOL   PauseAllSounds(int paused);
void   StopAllSounds();
void   SetMenuOpen(UINT val);
UINT   FindFreeSoundCopy(UINT id, UINT index);
BOOL ReleaseWavInfo(UINT id);
BOOL SetSoundPosition3D(int handle, D3DVECTOR * position);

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

int    __cdecl playSound(UINT bank, UINT soundID, D3DVECTOR * position);
UINT AddWavInfo(UINT id, void * fileBuf);

#endif
