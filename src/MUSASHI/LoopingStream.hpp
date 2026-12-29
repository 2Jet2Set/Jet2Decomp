/* JSRF Decompilation: MUSASHI/LoopingStream.hpp
A file's stream that loops, over a window of the file (CWindowedStream). Parts of it can be read as one byte each.
*/

#ifndef LOOPINGSTREAM_HPP
#define LOOPINGSTREAM_HPP

#include "CWindowedStream.hpp"
#include "Controller.hpp"

extern const IID IID_CLoopingStream;


// An offset in the stream, whole or as its two halves
union StreamPos {
	ULONGLONG QuadPart;
	struct {
		DWORD LowPart;
		DWORD HighPart;
	};
};
// A part of the stream that is read as one byte
struct FillRange {
	StreamPos start;  // 0x00
	StreamPos end;    // 0x08 0 the end of the window
	BYTE value;          // 0x10
};

typedef std::list<FillRange> FillRangeList;
struct CLoopingStream {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall Open(const char * path);
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags);
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position);
	virtual HRESULT __stdcall GetLength(ULONGLONG * length);
	virtual HRESULT __stdcall GetName(char * name, DWORD size);
	virtual HRESULT __stdcall SetLength(ULONGLONG * length);
	virtual HRESULT __stdcall SetParams(StreamParams * params);
	virtual HRESULT __stdcall GetParams(StreamParams * params);
	virtual HRESULT __stdcall AddRange(FillRange * range);
	virtual HRESULT __stdcall RemoveRange(FillRange * range);
	virtual ~CLoopingStream();

	CLoopingStream(IUnknown * outer);

	HRESULT __stdcall ReadWithoutLoop(void * buffer, DWORD size, DWORD * done, DWORD flags);

	IUnknown * outer;        // 0x04
	ULONG refCnt;            // 0x08
	CWindowedStream * inner;    // 0x0C
	DWORD loopCount;         // 0x10 -1 loops for ever
	DWORD loopStart;         // 0x14
	DWORD loopEnd;           // 0x18 0 the end of the window
	DWORD loopIndex;         // 0x1C the loops done
	DWORD blockAlign;        // 0x20
	BYTE silence;            // 0x24 the byte of silence
	FillRangeList ranges;    // 0x28
};

#endif
