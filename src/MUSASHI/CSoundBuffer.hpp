/* JSRF Decompilation: MUSASHI/CSoundBuffer.hpp
A sound that plays from one buffer, which holds all its data: a wrapper of an IDirectSoundBuffer. It keeps every setting it
was given, as it hands them out again. A sound can have copies of itself, to play more than once at a time.
*/

#ifndef CSOUNDBUFFER_HPP
#define CSOUNDBUFFER_HPP

#include <string.h>
#include "ClassFactory.hpp"
#include "Controller.hpp"
#include "SoundSystemFactory.hpp"

extern "C" __int64 __cdecl _allmul(__int64, __int64);
extern "C" __int64 __cdecl _alldiv(__int64, __int64);

#pragma intrinsic(_InterlockedIncrement)
extern LONG g_libraryObjectCount;              // the objects of the sound library alive
#pragma intrinsic(_InterlockedDecrement)
extern DSMIXBINVOLUMEPAIR g_mixBinVolumePairs[4];

#include <xtl.h>

struct IWaveStream;

// A source of the sound: its description, and the part of the data that is its own
struct SoundBlock : SoundDesc {
	IWaveStream *     stream;                   // 0x23C
	DWORD            startPosition;            // 0x240
	DWORD            endPosition;              // 0x244
	DWORD            loopStart;                // 0x248
	DWORD            loopEnd;                  // 0x24C
	WAVEFORMATEX *   format;                   // 0x250
};

struct Vec3 {
	float x;
	float y;
	float z;
};

// The settings that count, in the flags of EffectBlock
enum {
	SOUND_EFFECT_CHORUS_MONO = 0x1,
	SOUND_EFFECT_CHORUS_STEREO = 0x2,
	SOUND_EFFECT_DISTORTION = 0x4,
	SOUND_EFFECT_ECHO_MONO = 0x8,
	SOUND_EFFECT_ECHO_STEREO = 0x10,
	SOUND_EFFECT_FLANGE_MONO = 0x20,
	SOUND_EFFECT_FLANGE_STEREO = 0x40,
	SOUND_EFFECT_MINI_REVERB = 0x80,
	SOUND_EFFECT_I3DL2_REVERB = 0x100,
	SOUND_EFFECT_IIR = 0x200,
	SOUND_EFFECT_IIR2 = 0x400,
	SOUND_EFFECT_OSCILLATOR = 0x800,
	SOUND_EFFECT_RMS = 0x1000,
	SOUND_EFFECT_SPLITTER = 0x2000,
	SOUND_EFFECT_RATE_CONVERTER = 0x4000,
	SOUND_EFFECT_LFO = 0x8000,
	SOUND_EFFECT_ENVELOPE = 0x10000,
	SOUND_EFFECT_FILTER = 0x20000,
	SOUND_EFFECT_ALL_SET = 0x80000000           // FillParams: whatever the sound was given
};

// The settings of the effects of DirectSound. Those of an effect of the DSP image are its DSFX_*_PARAMS behind the State.
struct EffectBlock {
	DWORD    size;
	DWORD    flags;         // SOUND_EFFECT_*
	DWORD    effectIndex;   // in the image of the effects that is loaded
	DSMIXBINS mixBins;      // 0x00C
	DWORD    chorusMonoParams[2];
	DWORD    chorusStereoParams[2];
	DWORD    distortionParams[11];
	DWORD    echoMonoParams;
	DWORD    echoStereoParams;
	DWORD    flangeMonoParams[2];
	DWORD    flangeStereoParams[2];
	DWORD    miniReverbParams[30];
	DWORD    i3dl2ReverbParams[94];
	Vec3  iirParams;
	DWORD    iir2Params[5];
	DWORD    oscillatorParams[5];
	DWORD    rmsParams[13];         // sent one word behind its place in DSFX_RMS_PARAMS
	DWORD    splitterParams[9];
	DWORD    rateConverterParams[6];
	DWORD    lfoDesc[6];                 // the buffer's own, for SetLFO
	DWORD    envelopeDesc[10];           // SetEG
	DWORD    filterDesc[6];              // SetFilter
};

typedef std::vector<SoundBlock> SoundBlockVector;

struct CPositionNotifier;

typedef std::list<ISoundObject *> CopyList;
typedef CopyList::iterator CopyIterator;

// A source in the queue
struct QueueEntry {
	DWORD index;             // in the blocks
	DWORD flags;             // SOUND_QUEUE_*
};
typedef std::list<QueueEntry> QueueList;

struct CSoundBuffer : public ISoundObject {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) {
		HRESULT hr;
		if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_ISoundObject)) {
			*ppvObject = this;
			this->AddRef();
			hr = S_OK;
		} else if (this->owner != NULL) {
			hr = this->owner->QueryInterface(riid, ppvObject);
		} else {
			*ppvObject = NULL;
			hr = E_NOINTERFACE;
		}
		return hr;
	}
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCount); }
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall InitFromDesc(const SoundDesc * desc);
	virtual HRESULT __stdcall GetBufferInfo(BufferInfo * info);
	virtual HRESULT __stdcall MakeCopy(ISoundObject * * out);
	virtual HRESULT __stdcall FillParams(SoundParameters * params);
	virtual HRESULT __stdcall ApplyParams(const SoundParameters * params);
	virtual HRESULT __stdcall UpdatePlayback();
	virtual HRESULT __stdcall GetStateFlags(DWORD * flags);
	virtual HRESULT __stdcall StartPlaying(DWORD flags);
	virtual HRESULT __stdcall StopPlayback(DWORD flags);
	virtual HRESULT __stdcall SetPlayPosition(int ms, int origin);
	virtual HRESULT __stdcall SetVolumeRange(int minVolume, int maxVolume);
	virtual HRESULT __stdcall CreateNotifiedBuffer();
	virtual HRESULT __stdcall Reset();
	virtual HRESULT __stdcall SetFormat(const WAVEFORMATEX * format);
	virtual HRESULT __stdcall GetFormat(WAVEFORMATEX * * format);
	virtual HRESULT __stdcall NotImplemented(DWORD value) { return E_NOTIMPL; }
	virtual HRESULT __stdcall SetPaused(DWORD paused);
	virtual HRESULT __stdcall GetPlayPosition(LONGLONG * position, DWORD flags);
	virtual HRESULT __stdcall AddBlock(const SoundDesc * desc);
	virtual HRESULT __stdcall AddQueueEntry(int offset, DWORD flags);
	virtual HRESULT __stdcall StartQueueEntry(DWORD flags);
	virtual HRESULT __stdcall GetNextBlockIndex(UINT * out);
	virtual HRESULT __stdcall SetNextBlock(UINT index);
	virtual HRESULT __stdcall SetNotifyDescription(const NotifyDescription * description);
	virtual HRESULT __stdcall GetNotifyDescription(NotifyDescription * description);
	virtual HRESULT __stdcall GetLength(LONGLONG * length, DWORD flags);
	virtual ~CSoundBuffer();
	CSoundBuffer(IUnknown * owner);

	HRESULT __stdcall ApplyPendingSettings();
	HRESULT __stdcall CreateBuffer();
	HRESULT __stdcall GetVolumeFraction(int * out);

	HRESULT __stdcall GetFrequency(DWORD * out);
	HRESULT __stdcall Take3DInterface();
	HRESULT __stdcall SetVolumeFraction(int volume);
	HRESULT __stdcall SetFrequency(DWORD frequency);

	IUnknown *       owner;             // 0x04 asked for the interfaces this object doesn't have
	DWORD            refCount;          // 0x08
	LPDIRECTSOUND       directSound;       // 0x0C
	LPDIRECTSOUNDBUFFER directSoundBuffer; // 0x10
	LPDIRECTSOUND       listener;          // 0x14 of a primary buffer: the IDirectSound
	LPDIRECTSOUNDBUFFER buffer3D;          // 0x18 when it has a place: the buffer
	DSBUFFERDESC     bufferDesc;        // 0x1C
	// The settings to apply with the next update, whose blocks are the copies below
	SoundParameters  deferred;          // 0x34
	Listener3DBlock  listenerCopy;     // 0x7C
	Buffer3DBlock    buffer3DCopy;     // 0xBC
	DSI3DL2LISTENER  i3dl2ListenerCopy;   // 0x108
	DSI3DL2BUFFER   i3dl2SourceCopy;      // 0x138
	Listener3DBlock  listenerBlock;     // 0x15C
	Buffer3DBlock    buffer3DBlock;     // 0x19C
	DSI3DL2LISTENER  i3dl2Listener;     // 0x1E8
	DSI3DL2BUFFER    i3dl2Source;       // 0x218
	int              volume;            // 0x23C
	DWORD            frequency;         // 0x240
	DWORD            pausedState;        // 0x244 the state when it was paused, 0 when it isn't
	WAVEFORMATEX *   format;            // 0x248
	DWORD            startFlags;         // 0x24C of the last StartPlaying, SOUND_START_*
	DWORD            stopFlags;          // 0x250 SOUND_STOP_*
	DWORD            queueFlags;         // 0x254 SOUND_QUEUE_*
	int              fadeLevel;          // 0x258 0 to SOUND_VOLUME_FULL
	int              minVolume;         // 0x25C
	int              maxVolume;         // 0x260
	int              fadeStep;           // 0x264 by each update
	DWORD            loopCount;         // 0x268 how often the sound plays, INFINITE for ever
	DWORD            loopStart;         // 0x26C
	DWORD            loopEnd;           // 0x270
	DWORD            loopsPlayed;       // 0x274 how often the loop has played
	DWORD            startPosition;     // 0x278 the start of the data in the buffer, in bytes
	DWORD            endPosition;       // 0x27C the end
	DWORD            unused_0x280;
	DWORD            stateFlags;          // 0x284 SOUND_STATE_*
	DWORD            lastPosition;      // 0x288 the last position set
	SoundDesc        creation;          // 0x28C the description the object was made from
	CopyList       extraCopies;         // 0x4C8 made when all the copies play
	SoundObjectVector copies;            // 0x4D4
	SoundBlockVector blocks;            // 0x4E4
	DWORD            queuePosition;     // 0x4F4 -1 for none
	QueueList        queue;             // 0x4F8
	DSMIXBINS        descMixBins;       // 0x504 of bufferDesc
	EffectBlock      effects;           // 0x50C
	DSMIXBINVOLUMEPAIR mixBinVolumePairs[32];   // 0x860
	CPositionNotifier * notifier;       // 0x960
	void *           bufferData;        // 0x964
	DWORD            bufferBytes;       // 0x968
	// DSSPEAKER_*, never set: with AC3 a sound without a place would go to the centre speaker
	DWORD            speakerConfig;      // 0x96C
};

#endif
