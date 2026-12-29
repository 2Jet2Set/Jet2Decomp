/* JSRF Decompilation: MUSASHI/CMemStream.hpp
A stream over a buffer, the caller's or its own, that can be read, written and looped (CMemStreamFactory makes it). It has
a second interface that hands out the buffer. Parts of it can be read as one byte each.
*/

#ifndef CMEMSTREAM_HPP
#define CMEMSTREAM_HPP

#include "ClassFactory.hpp"
#include "Controller.hpp"
#include "StreamParams.hpp"
#include <list>

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

void * __cdecl operator new(size_t);

extern LONG g_memStreamCount;          // the memory streams alive
extern const IID IID_IMemoryStream;
extern const IID IID_IMemoryBuffer;

// The flags of the stream
#define STREAM_GROWABLE 1          // the buffer may be made larger

// The flags of ReadData and WriteData
#define XMO_LOOP    0x04           // go on at the start of the loop at its end
#define XMO_REWIND  0x08           // read from the start
#define XMO_FILL    0x10           // fill what is missing with silence; writing: the source is the byte to fill with
#define XMO_STREAM  0x20           // the other side is a stream

// ---- the range list ----

// A part of a stream that is read as one byte
struct SilentRange {
	ULARGE_INTEGER start;  // 0x00
	ULARGE_INTEGER end;    // 0x08
	BYTE           fill;   // 0x10
};

typedef std::list<SilentRange> SilentRangeList;
typedef SilentRangeList::iterator SilentRangeIt;

// ---- the interfaces ----

// Hands out the stream's buffer
struct __declspec(novtable) IMemoryBuffer {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG __stdcall AddRef() = 0;
	virtual ULONG __stdcall Release() = 0;
	virtual HRESULT __stdcall GetBuffer(void * * data, DWORD * capacity) = 0;
};

struct __declspec(novtable) IMemoryStream {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG __stdcall AddRef() = 0;
	virtual ULONG __stdcall Release() = 0;
	virtual HRESULT __stdcall InitStream(void * buffer, DWORD size) = 0;
	virtual HRESULT __stdcall ReadData(void * dest, DWORD size, DWORD * done, DWORD flags) = 0;
	virtual HRESULT __stdcall WriteData(const void * source, DWORD size, DWORD * written, DWORD flags) = 0;
	virtual HRESULT __stdcall Seek(LONG offset, DWORD origin) = 0;
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position) = 0;
	virtual HRESULT __stdcall GetLength(ULONGLONG * length) = 0;
	virtual HRESULT __stdcall SetLength(ULONGLONG * length) = 0;
	virtual HRESULT __stdcall EnsureLength(ULONGLONG * length) = 0;
	virtual HRESULT __stdcall ShrinkToLength() = 0;
	virtual HRESULT __stdcall SetStreamParams(StreamParams * params) = 0;
	virtual HRESULT __stdcall GetStreamParams(StreamParams * params) = 0;
	virtual HRESULT __stdcall AddRange(SilentRange * range) = 0;
	virtual HRESULT __stdcall RemoveRange(SilentRange * range) = 0;
	virtual HRESULT __stdcall Clone(IUnknown * * out) = 0;
};

// AddRef and Release of both interfaces, as the sound system has them (CMGameSound8Base). The count is the class's.
struct __declspec(novtable) CMemStreamBase : public IMemoryStream, public IMemoryBuffer {
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
};

struct CMemStream : public CMemStreamBase {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual HRESULT __stdcall InitStream(void * buffer, DWORD size);
	virtual HRESULT __stdcall ReadData(void * dest, DWORD size, DWORD * done, DWORD flags);
	virtual HRESULT __stdcall WriteData(const void * source, DWORD size, DWORD * written, DWORD flags);
	virtual HRESULT __stdcall Seek(LONG offset, DWORD origin);
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position);
	virtual HRESULT __stdcall GetLength(ULONGLONG * length);
	virtual HRESULT __stdcall SetLength(ULONGLONG * length);
	virtual HRESULT __stdcall EnsureLength(ULONGLONG * length);
	virtual HRESULT __stdcall ShrinkToLength();
	virtual HRESULT __stdcall SetStreamParams(StreamParams * params);
	virtual HRESULT __stdcall GetStreamParams(StreamParams * params);
	virtual HRESULT __stdcall AddRange(SilentRange * range);
	virtual HRESULT __stdcall RemoveRange(SilentRange * range);
	virtual HRESULT __stdcall Clone(IUnknown * * out);
	virtual HRESULT __stdcall GetBuffer(void * * data, DWORD * capacity);
	virtual ~CMemStream();

	CMemStream(IUnknown * outer);

	HRESULT __stdcall ReadToMemory(void * dest, DWORD size, DWORD * done, DWORD limit);
	HRESULT __stdcall ReadToStream(IMemoryStream * dest, DWORD size, DWORD * done, DWORD limit);

	IUnknown *    outer;            // 0x08
	LONG          refCnt;           // 0x0C
	BYTE *        data;            // 0x10
	DWORD         unused_0x14;
	ULONGLONG     capacity;         // 0x18 the size of the buffer, all ones when the caller didn't say
	ULONGLONG     length;           // 0x20 of the data
	ULONGLONG     position;         // 0x28
	DWORD         flags;            // 0x30 STREAM_GROWABLE
	DWORD         state;            // 0x34 bit 0 initialized, bit 1 the buffer is the stream's own
	DWORD         loopCount;        // 0x38 -1 loops for ever
	DWORD         loopIndex;        // 0x3C
	ULONGLONG     loopStart;        // 0x40
	ULONGLONG     loopEnd;          // 0x48 0 the end of the data
	ULONGLONG     windowStart;      // 0x50
	ULONGLONG     windowEnd;        // 0x58 0 the end of the data
	BYTE          silence;          // 0x60 the byte of silence
	DWORD         blockAlign;       // 0x64
	SilentRangeList ranges;           // 0x68
	DWORD         unused_0x74;
};

#endif
