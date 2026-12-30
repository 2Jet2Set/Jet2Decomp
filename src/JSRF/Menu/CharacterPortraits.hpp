/* JSRF Decompilation: JSRF/Menu/CharacterPortraits.hpp
The ADX middleware's declarations and the tables of the music, voice and sound effect files. The class
CCharacterPortraits is in CCharacterPortraits.hpp.
*/

#ifndef CHARACTERPORTRAITS_HPP
#define CHARACTERPORTRAITS_HPP

#include <string.h>
#include "CharacterGridMenu.hpp" // CModel, Motion
#include "../Effect/CLensFlare.hpp" // CModel, LightStack
#include "../../MUSASHI/MMatrix.hpp"
#include "../Files/SaveData.hpp"

#include "CPauseScreen.hpp"

#include "CCharacterPortraits.hpp"

#include "../Hud/CScrollingText.hpp"

// From CRI's cri_adxt.h and cri_xpts.h
#include "../Sound/CTrtADXStreamManagerXbox.hpp"
#include "../Actor/CSysPortalManager.hpp"
typedef int Sint32;
typedef short Sint16;
#define ADXT_IBUF_XLEN (36)
#define ADXT_OBUF_DIST (0x2060)
#define ADXT_PLY_STM (1)
#define ADXT_CALC_IBUFSIZE0(nch, sfreq) (25000*(nch)*((sfreq)/1000)/44)
#define ADXT_CALC_IBUFSIZE(nch, nstm, sfreq) \
	((ADXT_CALC_IBUFSIZE0(nch, sfreq)*((nstm)+1)+2048)/2048*2048+ADXT_IBUF_XLEN)
#define ADXT_CALC_OBUFSIZE(nch) (ADXT_OBUF_DIST*(nch)*sizeof(Sint16))
#define ADXT_CALC_WORK(nch, stmflg, nstm, sfreq) \
	(ADXT_CALC_IBUFSIZE(nch, nstm, sfreq)*(stmflg) + ADXT_CALC_OBUFSIZE(nch) + 64)
	extern "C" ADXT ADXT_Create(Sint32 maxnch, void * work, Sint32 worksize);
	extern "C" void ADXT_Destroy(ADXT adxt);
	extern "C" void ADXT_Stop(ADXT adxt);
	extern "C" void ADXT_Pause(ADXT adxt, Sint32 sw);
	extern "C" void ADXT_SetAutoRcvr(ADXT adxt, Sint32 rmode);
	extern "C" void ADXT_SetLpFlg(ADXT adxt, int flg);
	extern "C" void ADXT_SetWaitPlayStart(ADXT adxt, Sint32 flg);
	extern "C" Sint32 ADXT_GetNumSmplObuf(ADXT adxt, Sint32 chno);
	extern "C" Sint32 ADXT_GetErrCode(ADXT adxt);
	extern "C" Sint32 ADXT_GetStat(ADXT adxt);
	extern "C" void ADXT_SetOutVol(ADXT adxt, Sint32 vol);
	extern "C" void ADXT_StartFname(ADXT adxt, char * fname);

// A file of the ADX tables g_musicMapping, g_voiceLineMapping and g_soundEffectMapping, ended by id -1
struct FileMapping {
	int    id;
	char * path;
};
extern const FileMapping g_musicMapping[56];
extern const FileMapping g_voiceLineMapping[623];
extern const FileMapping g_soundEffectMapping[17];
extern char g_voiceLinePathBuf[260];
extern "C" void ADXT_Finish();
extern "C" void ADXXB_ShutdownDvdFs();

// The songs of the music numbers from 100 on: the one that plays, and the one that
// plays while altSongFlag is set
struct StageSongs {
	int normal;
	int alternative;
};
extern const StageSongs g_stageSongs[];
// The music numbers 0x50 to 0x5F pick one of up to ten songs at random: g_randomSongChoices is the entry of 0x50
struct RandomSongs {
	UINT count;
	int  songs[10];
};
extern const RandomSongs g_randomSongChoices[];

#endif
