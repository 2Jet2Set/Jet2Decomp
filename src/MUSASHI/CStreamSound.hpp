/* JSRF Decompilation: MUSASHI/CStreamSound.hpp
A sound that is streamed: its buffer has two regions, and one is filled while the other plays. Behind it the notifier that
both sounds have, which tells when a sound comes to a point.
*/

#ifndef CSTREAMSOUND_HPP
#define CSTREAMSOUND_HPP

#include "CSoundBuffer.hpp"

#pragma intrinsic(_InterlockedIncrement)

extern const IID IID_CPositionNotifier;

#pragma pack(push, 4)
struct CPositionNotifier {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall SetWatchedObject(ISoundObject * object);
	virtual HRESULT __stdcall CheckPoints();
	virtual HRESULT __stdcall ClearLastPosition();
	virtual HRESULT __stdcall SetDescription(const NotifyDescription * description);
	virtual HRESULT __stdcall GetDescription(NotifyDescription * description);
	virtual ~CPositionNotifier();

	CPositionNotifier(IUnknown * owner);

	IUnknown *   owner;             // 0x04
	ULONG        refCnt;            // 0x08
	ISoundObject * object;          // 0x0C the sound it watches
	NotifyDescription description;     // 0x10
	unsigned __int64 last;          // 0x28 the position at the last check, in bytes
};
#pragma pack(pop)

// A region of the buffer and the part of the stream that it holds
#pragma pack(push, 4)
struct LockRegion {
	unsigned __int64 start;
	unsigned __int64 end;
	DWORD filled;                // no code reads it
	IWaveStream * stream;
};
#pragma pack(pop)

// The state of a streamed sound
enum {
	STREAM_STATE_PLAYING = 0x1,
	STREAM_STATE_REPEATS = 0x2,
	STREAM_STATE_FILLING = 0x4,                 // a region is locked and being read into
	STREAM_STATE_ENDED = 0x10,                  // stop when the region that plays is over
	STREAM_STATE_STOP = 0x20,                   // stop once the region is finished
	STREAM_STATE_UNFINISHED = 0x40              // FinishRegion has failed
};

struct CStreamSound : public ISoundObject {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall InitFromDesc(const SoundDesc * desc);
	virtual HRESULT __stdcall GetBufferInfo(BufferInfo * info);
	virtual HRESULT __stdcall MakeCopy(ISoundObject * * out) { return E_NOTIMPL; }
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
	virtual HRESULT __stdcall SetFormat(const WAVEFORMATEX * format) { return E_NOTIMPL; }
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
	virtual ~CStreamSound();

	CStreamSound(IUnknown * owner);

	HRESULT __stdcall ApplyPendingSettings();
	HRESULT __stdcall GetVolumeFraction(int * out);
	HRESULT __stdcall GetFrequency(DWORD * out);
	HRESULT __stdcall SetVolumeFraction(int fraction);
	HRESULT __stdcall SetFrequency(DWORD frequency);
	HRESULT __stdcall FinishRegion();
	HRESULT __stdcall CreateBuffer();
	HRESULT __stdcall FillRegion(DWORD index);

	IUnknown *       owner;             // 0x04 asked for the interfaces this object doesn't have
	ULONG            refCnt;            // 0x08
	LPDIRECTSOUND       directSound;       // 0x0C
	LPDIRECTSOUNDBUFFER directSoundBuffer; // 0x10
	LPDIRECTSOUNDBUFFER buffer3D;          // 0x14 when the sound has a place: the buffer
	DSBUFFERDESC     bufferDesc;          // 0x18
	SoundParameters  pendingParams;          // 0x30 to apply with the next update
	Buffer3DBlock      block3D;          // 0x78
	DSI3DL2BUFFER    i3dl2Source;          // 0xC4
	int              volume;            // 0xE8
	DWORD            frequency;         // 0xEC
	DWORD            pausedState;          // the state when it was paused, 0 when it isn't
	WAVEFORMATEX *   format;            // 0xF4
	DWORD            startFlags;        // SOUND_START_*
	DWORD            stopFlags;         // SOUND_STOP_*
	DWORD            queueFlags;        // SOUND_QUEUE_*
	int              fadeLevel;         // 0 to SOUND_VOLUME_FULL
	int              minVolume;         // 0x108
	int              maxVolume;         // 0x10C
	int              fadeStep;         // by each update
	DWORD            unused_0x114;
	DWORD            unused_0x118;
	DWORD            unused_0x11C;
	DWORD            regionSize;         // in bytes
	BYTE *           lockedData;         // the region that is being filled
	DWORD            lockedSize;
	IWaveStream * stream;           // 0x12C of the block that plays
	DWORD            unused_0x130;
	SoundDesc    description;       // 0x134
	DWORD            lastCursor;
	DWORD            unused_0x374;
	DWORD            lastTickCount;         // of the last start or stop
	DWORD            unused_0x37C;
	DWORD            state;             // 0x380 STREAM_STATE_*
	DWORD            unused_0x384;
	LockRegion   regions[2];        // 0x388
	DWORD            region;            // 0x3B8 the one filled last
	SoundBlockVector    blocks;            // 0x3BC
	int              queuePosition;     // 0x3CC -1 for none
	QueueList     queue;             // 0x3D0
	DWORD            bytesToRead;
	DWORD            bytesRead;
	EffectBlock      effects;           // 0x3E4
	DSMIXBINVOLUMEPAIR mixBinVolumePairs[32];   // 0x738
	CPositionNotifier *   notifier;          // 0x838
	DSMIXBINS        descMixBins;                  // of bufferDesc
	// DSSPEAKER_*, never set: with AC3 a sound without a place would go to the centre speaker
	DWORD            speakerConfig;
};

#include "CWave.hpp"

#endif
