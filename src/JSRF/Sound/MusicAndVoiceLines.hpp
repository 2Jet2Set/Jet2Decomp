/* JSRF Decompilation: JSRF/Sound/MusicAndVoiceLines.hpp
The functions of CTrtADXStreamManagerXbox.cpp and CSoundSources.cpp.
*/

#ifndef MUSICANDVOICELINES_HPP
#define MUSICANDVOICELINES_HPP

#include "../Menu/CharacterPortraits.hpp"

#include "../../MUSASHI/ISoundDirectSound.hpp"
#include "../../MUSASHI/ISoundSystem.hpp"
extern ISoundSystem * g_soundSystem;

#include <xtl.h>

	extern "C" void ADXXB_SetupDvdFs(UINT * sprmd);
extern "C" void ADXXB_SetupSound(void * ds);
extern "C" void ADXM_SetupThrd(int tprm);
extern "C" void ADXT_Init();

HRESULT StartADX();
void PlaySong(int id, int fadeIn, int fadeOut);
void StartJingle(int id, UINT frames);
void playVoiceLine(UINT voiceLineId);
void PlayStreamEffect(int id);
void PrepareVoiceStream(int slot, int id);
void setMusic(int id, UINT fadeFrames);

#include "CSoundSources.hpp"

// The sounds of the sources; the distances are not used
struct SourceSound {
	int soundId;
	float nearDistance;
	float farDistance;
};
extern SourceSound g_sourceSounds[];
float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);

void AddSoundSource(int entry, D3DVECTOR * place, float nearDistance, float farDistance);
void ClearSoundSources();

#endif
