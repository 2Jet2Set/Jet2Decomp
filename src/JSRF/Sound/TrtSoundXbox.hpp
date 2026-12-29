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
	enum {
		FLAG_NOT_IN_MENUS            = 1 <<  0, // nor in a demo
		FLAG_NOT_IN_CHARACTER_SELECT = 1 <<  1,
		FLAG_NO_PLACE                = 1 << 16
	};

	DWORD oneShot;          // 0: it loops
	DWORD flags;      // 0x04, FLAG_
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
BOOL   StopSoundOfBank(UINT bank, UINT soundID);
BOOL   StopSound(int handle);
BOOL   IsSoundPlaying(int handle);
BOOL   IsSoundOfBankPlaying(UINT bank, UINT soundID);
BOOL   PauseAllSounds(int paused);
void   StopAllSounds();
void   SetMenuOpen(UINT val);
UINT   FindFreeSoundCopy(UINT bank, UINT soundID);   // the first copy that does not play, or the first of all
BOOL ReleaseWavInfo(UINT id);
BOOL SetSoundPosition3D(int handle, D3DVECTOR * position);

int    __cdecl playSound(UINT bank, UINT soundID, D3DVECTOR * position);
UINT AddWavInfo(UINT id, void * fileBuf);

#endif
