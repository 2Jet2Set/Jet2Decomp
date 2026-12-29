/* JSRF Decompilation: MUSASHI/ISoundObject.hpp
The interface of MUSASHI's sound objects (interface id 0x001E393C): CSoundBuffer, which plays from one buffer, and
CStreamSound, which streams into it. The sound manager holds its sounds through it. */

#ifndef ISOUNDOBJECT_HPP
#define ISOUNDOBJECT_HPP

#include <xtl.h>
#include "SoundParameters.hpp"

struct ISoundObject;

// What a sound object is made from (0x23C bytes); the flags say which fields are valid. The object keeps it, and every
// block of its vector starts with one.
struct SoundDesc {
	DWORD          size;         // 0x000 0x23C
	DWORD          flags;        // 0x004
	LPDIRECTSOUND  directSound;  // 0x008 (flag 0x1)
	union {
		DWORD               bufferFlags;   // 0x00C the flags of the DSBUFFERDESC (flag 0x2)
		LPDIRECTSOUNDBUFFER buffer;        // 0x00C a buffer to share (flag 0x2000)
	};
	union {
		char       directory[0x104];     // 0x010 the directory of the file (flag 0x4)
		struct {                         // a resource
			DWORD  module;               // 0x010 (flag 0x20)
			DWORD  type;                 // 0x014 (flag 0x40)
			DWORD  name;                 // 0x018 (flag 0x80)
			WORD   language;             // 0x01C (flag 0x100)
		};
		struct {                         // a RIFF wave in memory
			void * data;                 // 0x010 (flag 0x200)
			DWORD  dataSize;             // 0x014 (flag 0x400), or the size of an empty buffer
		};
		struct {                         // a copy of another object
			ISoundObject * object;       // 0x010 (flag 0x8000)
			DWORD  objectStart;          // 0x014 (flag 0x10000)
			DWORD  objectEnd;            // 0x018 (flag 0x20000)
		};
	};
	char           fileName[0x104];      // 0x114 (flag 0x8)
	DWORD          regionLength;         // 0x218 the length of a region of a stream object, in milliseconds (flag 0x10)
	DWORD          algorithmGuid[4];     // 0x21C (flag 0x1000)
	WAVEFORMATEX * format;               // 0x22C (flag 0x800)
	DWORD          unused_0x230;
	DWORD          defaultStartFlags;    // 0x234 the flags that StartPlaying adds for its flag 0x20
	DWORD          copyCount;            // 0x238 the number of copies of itself the object makes
};

// What GetBufferInfo fills (0x10 bytes).
struct BufferInfo {
	DWORD size;              // 0x00 0x10
	DWORD reserved1;         // 0x04
	DWORD bufferBytes;       // 0x08
	DWORD reserved2;         // 0x0C
};

// What the position notifier watches for (0x18 bytes): the flags (0x10 the end, 0x20 the loop end,
// 0x40 and 0x80 the same a little before, 1 the time at +0x08; 2 signals the event, 4 calls
// the callback with the object, the flags that fired and the context).
struct NotifyDescription {
	DWORD  size;        // 0x00 0x18
	DWORD  flags;       // 0x04
	DWORD  time;        // 0x08 milliseconds, or bytes with the sign bit of the flags
	HANDLE event;       // 0x0C
	void (__stdcall * callback)(ISoundObject * object, DWORD fired, void * context);   // 0x10
	void * context;     // 0x14
};

// Layout: stand-in (CSoundBuffer and CStreamSound are cast to it; derived from it, their objects get a copy of its
// constructor, which moves the fold)
struct __declspec(novtable) ISoundObject {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject) = 0;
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
