/* JSRF Decompilation: MUSASHI/ISoundObject.hpp
The interface of a sound: CSoundBuffer plays it from one buffer, CStreamSound streams it. */

#ifndef ISOUNDOBJECT_HPP
#define ISOUNDOBJECT_HPP

#include <xtl.h>
#include "SoundParameters.hpp"
#include "SoundCreationEntry.hpp"

struct ISoundObject;

// The members that count, in the flags of SoundDesc
enum {
	SOUND_DESC_DIRECT_SOUND = 0x1,
	SOUND_DESC_BUFFER_FLAGS = 0x2,
	SOUND_DESC_DIRECTORY = 0x4,
	SOUND_DESC_FILE_NAME = 0x8,
	SOUND_DESC_FILE = SOUND_DESC_DIRECTORY | SOUND_DESC_FILE_NAME,
	SOUND_DESC_REGION_LENGTH = 0x10,
	SOUND_DESC_MODULE = 0x20,
	SOUND_DESC_RESOURCE_TYPE = 0x40,
	SOUND_DESC_RESOURCE_NAME = 0x80,
	SOUND_DESC_LANGUAGE = 0x100,
	SOUND_DESC_RESOURCE = SOUND_DESC_MODULE | SOUND_DESC_RESOURCE_TYPE | SOUND_DESC_RESOURCE_NAME | SOUND_DESC_LANGUAGE,
	SOUND_DESC_DATA = 0x200,
	SOUND_DESC_DATA_SIZE = 0x400,
	SOUND_DESC_WAVE = SOUND_DESC_FILE | SOUND_DESC_RESOURCE | SOUND_DESC_DATA | SOUND_DESC_DATA_SIZE,
	SOUND_DESC_FORMAT = 0x800,
	SOUND_DESC_ALGORITHM = 0x1000,
	SOUND_DESC_BUFFER = 0x2000,
	SOUND_DESC_OBJECT = 0x8000,
	SOUND_DESC_OBJECT_START = 0x10000,
	SOUND_DESC_OBJECT_END = 0x20000,
	SOUND_DESC_SHARED_DATA = 0x40000000,        // the copy plays the data of the sound itself
	SOUND_DESC_BUFFER_LATER = 0x80000000        // the buffer waits for CreateNotifiedBuffer
};

// What a sound is made from
struct SoundDesc {
	DWORD          size;         // 0x000
	DWORD          flags;        // 0x004 SOUND_DESC_*
	LPDIRECTSOUND  directSound;  // 0x008
	union {
		DWORD               bufferFlags;   // 0x00C DSBCAPS_*
		LPDIRECTSOUNDBUFFER buffer;        // 0x00C to share
	};
	union {
		char       directory[MAX_PATH];  // 0x010
		struct {                         // a resource
			DWORD  module;               // 0x010
			DWORD  type;                 // 0x014
			DWORD  name;                 // 0x018
			WORD   language;             // 0x01C
		};
		struct {                         // a RIFF wave in memory
			void * data;                 // 0x010
			DWORD  dataSize;             // 0x014 of the data, or of an empty buffer
		};
		struct {                         // a copy of another sound
			ISoundObject * object;       // 0x010
			DWORD  objectStart;          // 0x014
			DWORD  objectEnd;            // 0x018
		};
	};
	char           fileName[MAX_PATH];   // 0x114
	DWORD          regionLength;         // 0x218 of a streamed sound, in milliseconds
	DWORD          algorithmGuid[4];     // 0x21C
	WAVEFORMATEX * format;               // 0x22C
	DWORD          unused_0x230;
	DWORD          defaultStartFlags;    // 0x234 SOUND_START_*, or SOUND_QUEUE_* of a further source
	DWORD          copyCount;            // 0x238 how many copies of itself a sound makes
};

// How StopPlayback stops it
enum {
	SOUND_STOP_FADE = 0x1,
	SOUND_STOP_COPIES = 0x2,                    // its copies too
	SOUND_STOP_DEFERRED = 0x80000000            // with the next update
};

// How AddQueueEntry and StartQueueEntry treat the queue
enum {
	SOUND_QUEUE_ORIGIN = 0xF,                   // FILE_BEGIN, FILE_CURRENT or FILE_END, what the offset counts from
	SOUND_QUEUE_FADE = 0x10,                    // fade out first
	SOUND_QUEUE_KEEP = 0x20,                    // only keep the flags
	SOUND_QUEUE_RESTART = 0x40,                 // the queue starts again at this entry
	SOUND_QUEUE_LAST = 0x80,                    // after this one
	SOUND_QUEUE_ANEW = 0x100,                   // from the first block
	SOUND_QUEUE_EMPTY = 0x200,                  // throw away what is in it
	SOUND_QUEUE_DEFERRED = 0x80000000           // with the next update
};

// GetPlayPosition and GetLength: in bytes, else in milliseconds
enum { SOUND_IN_BYTES = 1 };

struct BufferInfo {
	DWORD size;              // 0x00
	DWORD reserved1;         // 0x04
	DWORD bufferBytes;       // 0x08
	DWORD reserved2;         // 0x0C
};

// The moments of a sound to tell about, and how
enum {
	SOUND_NOTIFY_TIME = 0x1,
	SOUND_NOTIFY_EVENT = 0x2,                   // set the event
	SOUND_NOTIFY_CALLBACK = 0x4,                // call back with the moments that have come
	SOUND_NOTIFY_END = 0x10,
	SOUND_NOTIFY_LOOP_END = 0x20,
	SOUND_NOTIFY_BEFORE_END = 0x40,             // a thirtieth of a second
	SOUND_NOTIFY_BEFORE_LOOP_END = 0x80,
	SOUND_NOTIFY_IN_BYTES = 0x80000000          // the time, else it is in milliseconds
};

struct NotifyDescription {
	DWORD  size;        // 0x00
	DWORD  flags;       // 0x04 SOUND_NOTIFY_*
	DWORD  time;        // 0x08
	HANDLE event;       // 0x0C
	void (__stdcall * callback)(ISoundObject * object, DWORD fired, void * context);   // 0x10
	void * context;     // 0x14
};

struct __declspec(novtable) ISoundObject {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall InitFromDesc(const SoundDesc * desc) = 0;
	virtual HRESULT __stdcall GetBufferInfo(BufferInfo * info) = 0;
	virtual HRESULT __stdcall MakeCopy(ISoundObject * * out) = 0;
	virtual HRESULT __stdcall FillParams(SoundParameters * params) = 0;
	virtual HRESULT __stdcall ApplyParams(const SoundParameters * params) = 0;
	virtual HRESULT __stdcall UpdatePlayback() = 0;
	virtual HRESULT __stdcall GetStateFlags(DWORD * flags) = 0;
	virtual HRESULT __stdcall StartPlaying(DWORD flags) = 0;
	virtual HRESULT __stdcall StopPlayback(DWORD flags) = 0;
	virtual HRESULT __stdcall SetPlayPosition(int ms, int origin) = 0;
	virtual HRESULT __stdcall SetVolumeRange(int minVolume, int maxVolume) = 0;
	virtual HRESULT __stdcall CreateNotifiedBuffer() = 0;
	virtual HRESULT __stdcall Reset() = 0;
	virtual HRESULT __stdcall SetFormat(const WAVEFORMATEX * format) = 0;
	virtual HRESULT __stdcall GetFormat(WAVEFORMATEX * * format) = 0;
	virtual HRESULT __stdcall NotImplemented(DWORD value) = 0;
	virtual HRESULT __stdcall SetPaused(DWORD paused) = 0;
	virtual HRESULT __stdcall GetPlayPosition(LONGLONG * position, DWORD flags) = 0;
	virtual HRESULT __stdcall AddBlock(const SoundDesc * desc) = 0;
	virtual HRESULT __stdcall AddQueueEntry(int offset, DWORD flags) = 0;
	virtual HRESULT __stdcall StartQueueEntry(DWORD flags) = 0;
	virtual HRESULT __stdcall GetNextBlockIndex(UINT * index) = 0;
	virtual HRESULT __stdcall SetNextBlock(UINT index) = 0;
	virtual HRESULT __stdcall SetNotifyDescription(const NotifyDescription * description) = 0;
	virtual HRESULT __stdcall GetNotifyDescription(NotifyDescription * description) = 0;
	virtual HRESULT __stdcall GetLength(LONGLONG * length, DWORD flags) = 0;
};
extern const IID IID_ISoundObject;

#endif
