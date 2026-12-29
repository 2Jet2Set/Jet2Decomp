/* JSRF Decompilation: JSRF/Sound/MusicAndVoiceLines.hpp
The functions of CTrtADXStreamManagerXbox.cpp and CSoundSources.cpp.
*/

#ifndef MUSICANDVOICELINES_HPP
#define MUSICANDVOICELINES_HPP

#include "../Menu/CharacterPortraits.hpp"

#include "../../MUSASHI/ISoundDirectSound.hpp"
#include "../../MUSASHI/ISoundSystem.hpp"
#include "../../MUSASHI/MMath.hpp"

#include <xtl.h>
#include "TrtSoundXbox.hpp"

	extern "C" void ADXXB_SetupDvdFs(UINT * sprmd);
extern "C" void ADXXB_SetupSound(void * ds);
extern "C" void ADXM_SetupThrd(int tprm);
extern "C" void ADXT_Init();

#include "CSoundSources.hpp"

// The sounds of the sources; the distances are not used
struct SourceSound {
	int soundId;
	float nearDistance;
	float farDistance;
};
extern SourceSound g_sourceSounds[];

#endif
