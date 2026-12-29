/* JSRF Decompilation: JSRF/Sound/CTrtADXStreamManagerXbox.hpp
CTrtADXStreamManagerXbox, which streams the music, the voices and the ambient sounds.
*/
#ifndef CTRTADXSTREAMMANAGERXBOX_HPP
#define CTRTADXSTREAMMANAGERXBOX_HPP

#include "../Event/Action.hpp"

// A stream of CRI ADX (cri_adxt.h)
struct ADX_TALK;
typedef ADX_TALK * ADXT;

// What a stream plays. The four streams are music, music or voice, voice, and effects.
enum AdxType {
	ADXTYPE_MUSIC      = 1,
	ADXTYPE_VOICELINE1 = 2,
	ADXTYPE_EFFECT     = 3,
	ADXTYPE_VOICELINE2 = 4,
	ADXTYPE_VOICELINE3    = 5
};

struct CTrtADXStreamManagerXbox : CActBase {
	DWORD unused_0x44;
	char * workAreas[4];            // 0x48
	float  volumeMusic;             // 0x58
	float  volumeSfx;               // 0x5C
	int    errorCode;               // 0x60
	DWORD  unused_0x64;
	ADXT   handles[4];              // 0x68
	int    musicAdxType;            // 0x78, the stream that plays the music, 0 or 1
	UINT   streamState[4]; // 0x7C, of the music: 0 stopped, 1 plays, 2 waits
	float  streamVolumes[4]; // 0x8C, 0 to 1
	int    currentSongId;           // 0x9C
	int    effectId;               // 0xA0
	int    otherMusicStarting;      // 1 until the other music stream has loaded
	DWORD  streamFades[2];          // 0xA8, by music stream: it fades when the music goes over
	DWORD  pad_0xB0[2];
	int    nextSongId;              // of the other music stream
	UINT musicState;                // 0 stopped, 1 loads, 2 plays
	UINT voiceLine1State;           // of the third stream
	UINT voiceLine2State;           // of the second stream
	UINT effectState;               // of the fourth stream
	UINT jingleState;               // of the second stream
	float  fadeStep[4];             // 0xD0, a frame
	float  fadeTarget[4];             // 0xE0
	UINT   streamFading[4]; // 0xF0
	UINT   fadeEnd;               // at the target: 0 plays on, 1 stops, 2 is paused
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

#endif
