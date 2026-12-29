/* JSRF Decompilation: JSRF/Sound/CTrtADXStreamManagerXbox.hpp
CTrtADXStreamManagerXbox, which streams the music, the voices and the ambient sounds.
*/
#ifndef CTRTADXSTREAMMANAGERXBOX_HPP
#define CTRTADXSTREAMMANAGERXBOX_HPP

#include "../Event/Action.hpp"

// A stream of CRI ADX (cri_adxt.h)
struct ADX_TALK;
typedef ADX_TALK * ADXT;

// What ADXT_GetStat gives for a stream that does not play
#define ADXT_STAT_STOP    0
#define ADXT_STAT_PLAYEND 5

// The music, each by its file in Z_ADX/BGM, and what setMusic turns into one
enum eSONG {
	eSONG_TITLE,
	eSONG_CLEAR     = 0xA,  // 10 to 19 are played beside the music (StartJingle)
	eSONG_G_OVER,
	eSONG_DJ_DEMO1  = 0x14,
	eSONG_CLR_DJ1,
	eSONG_GRACE     = 0x19,
	eSONG_SET_04,
	eSONG_ENDING_S,
	eSONG_ENDING_L,
	eSONG_G_PARK    = 0x1E, // the songs of the garage begin
	eSONG_AISLE10,
	eSONG_ANSWER,
	eSONG_BABY_T,
	eSONG_BIRTHDAY,
	eSONG_BOKFRESH,
	eSONG_BOUNCE,
	eSONG_BUTTRFLY,
	eSONG_CONCEPT,
	eSONG_DEALER,
	eSONG_FUTURE,
	eSONG_INTENT,
	eSONG_KOTO,
	eSONG_LATCHULA,
	eSONG_LETMOM,
	eSONG_LOVELOVE,
	eSONG_MIC,
	eSONG_MODEL,
	eSONG_OLDIES,
	eSONG_POOMPOOM,
	eSONG_ROCKITON,
	eSONG_SCRAPPY,
	eSONG_SNEAKMAN,
	eSONG_VICTORY,
	eSONG_WHATBOUT,
	eSONG_PATHETIC,
	eSONG_LIKEIT,
	eSONG_SWEET,
	eSONG_THATS,
	eSONG_GRACE2,
	eSONG_S_SET_01A,        // the stages' sets begin (g_stageSongs)
	eSONG_S_SET_01B,
	eSONG_S_SET_02A,
	eSONG_S_SET_02B,
	eSONG_S_SET_03A,
	eSONG_S_SET_05A,
	eSONG_S_SET_05B,
	eSONG_S_SET_06,
	eSONG_SET_06,
	eSONG_S_SET_07A,
	eSONG_S_SET_07B,
	eSONG_S_SET_08A,
	eSONG_S_SET_08B,
	eSONG_S_SET_09A,
	eSONG_S_SET_09B,
	eSONG_S_SET_03B,
	eSONG_RANDOM    = 0x50, // any song of the first list of g_randomSongChoices, then the other two
	eSONG_STAGE     = 100   // the set of the first stage, then those of the other seven
};

// What a stream plays. The four streams are music, music or voice, voice, and effects.
enum AdxType {
	ADXTYPE_MUSIC      = 1,
	ADXTYPE_VOICELINE1 = 2,
	ADXTYPE_EFFECT     = 3,
	ADXTYPE_VOICELINE2 = 4,
	ADXTYPE_VOICELINE3    = 5
};

// What GetMusicState, GetJingleState and GetVoiceLineState give
enum eSTREAMSTATE {
	eSTREAMSTATE_STOPPED,
	eSTREAMSTATE_LOADS,
	eSTREAMSTATE_PLAYS
};

// What a stream does when its fade is over (FadeStream)
enum eSTREAMFADEEND {
	eSTREAMFADEEND_PLAYSON,
	eSTREAMFADEEND_STOPS,
	eSTREAMFADEEND_PAUSES
};

struct CTrtADXStreamManagerXbox : CActBase {
	// streamState, of the two streams of the music
	enum {
		MUSIC_STOPPED,
		MUSIC_PLAYS,
		MUSIC_WAITS
	};

	DWORD unused_0x44;
	char * workAreas[4];            // 0x48
	float  volumeMusic;             // 0x58
	float  volumeSfx;               // 0x5C
	int    errorCode;               // 0x60
	DWORD  unused_0x64;
	ADXT   handles[4];              // 0x68
	int    musicAdxType;            // 0x78, the stream that plays the music, 0 or 1
	UINT   streamState[4]; // 0x7C, MUSIC_
	float  streamVolumes[4]; // 0x8C, 0 to 1
	int    currentSongId;           // 0x9C, eSONG
	int    effectId;               // 0xA0
	int    otherMusicStarting;      // 1 until the other music stream has loaded
	DWORD  streamFades[2];          // 0xA8, by music stream: it fades when the music goes over
	DWORD  unused_0xB0[2];
	int    nextSongId;              // of the other music stream
	UINT musicState;                // eSTREAMSTATE, as the four below
	UINT voiceLine1State;           // of the third stream
	UINT voiceLine2State;           // of the second stream
	UINT effectState;               // of the fourth stream
	UINT jingleState;               // of the second stream
	float  fadeStep[4];             // 0xD0, a frame
	float  fadeTarget[4];             // 0xE0
	UINT   streamFading[4]; // 0xF0
	UINT   fadeEnd;               // eSTREAMFADEEND
	int    sameSongAllowed;         // 0: setMusic does nothing for the song that plays
	int    altSongFlag;             // the stages play their second set
	DWORD  stageSongPicked;         // 1 once a stage's set was chosen
	DWORD  musicDucked;             // the music is down for a jingle

	CTrtADXStreamManagerXbox(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CTrtADXStreamManagerXbox();
	virtual void Exec0Default();
	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }

	int    getAdxIndex(AdxType type, int id);
	char * getVoiceLinePath(int mappingIndex);
	void   Stop(UINT handle);
	void   SetPause(AdxType type, BOOL val);
	void   SetWaitPlayStart(AdxType type, BOOL val);
	void   SetVolumes();
	void   StepMusicFades();
	void   Play(AdxType type, int id);
	void   UpdateStreamStates();
	void   UpdateSongFlag(int number);
};

void FadeOutMusic(UINT frames);
void FadeStream(int slot, UINT mode, float target, UINT frames);
UINT GetJingleState();
UINT GetMusicState();
UINT GetVoiceLine1State();
UINT GetVoiceLineState(int which);
void PauseVoiceLine(int paused);
void PlaySong(int id, int fadeIn, int fadeOut);
void PlayStreamEffect(int id);
void PrepareVoiceStream(int slot, int id);
void ResumeVoiceStream(int slot);
HRESULT StartADX();
void StartJingle(int id, UINT frames);
void StopJingle();
void StopVoiceLines();
void pauseMusicVoiceStreams(BOOL paused);
void playVoiceLine(UINT voiceLineId);
void setMusic(int id, UINT fadeFrames);
void SetEffectVolume(float volume);
int ShutdownAdx();
void StopEffectStream();
void StopVoiceLine();
void SwitchMusic(int prepare);

#endif
