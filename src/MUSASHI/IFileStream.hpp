/* JSRF Decompilation: MUSASHI/IFileStream.hpp
The interface of the library's streams: a file or a buffer (CFileStream, from OpenStream), a RIFF file (CMRIFFFile) and
its wave (CWave). */

#ifndef IFILESTREAM_HPP
#define IFILESTREAM_HPP

#include <xtl.h>
#include "StreamParams.hpp"

struct SilentRange;

// What a stream is opened on
enum {
	STREAM_OPEN_RESOURCE = 1,        // no stream does it: E_INVALIDARG
	STREAM_OPEN_MEMORY = 2,          // the name is the buffer
	STREAM_OPEN_FILE = 4,
	STREAM_OPEN_THREAD = 8           // starts the thread that reads
};

// What GetStatus tells
enum {
	STREAM_STATUS_END = 1,           // the stream is at its end
	STREAM_STATUS_PENDING = 2        // a request runs
};

struct __declspec(novtable) IFileStream {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG __stdcall AddRef() = 0;
	virtual ULONG __stdcall Release() = 0;
	// name is a file of directory, a buffer of that size or a resource of the module, by the flags
	virtual HRESULT __stdcall Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags) = 0;
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags) = 0;
	virtual HRESULT __stdcall Seek(int offset, DWORD origin) = 0;
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position) = 0;
	virtual HRESULT __stdcall GetLength(ULONGLONG * length) = 0;
	virtual HRESULT __stdcall GetName(char * name, DWORD size) = 0;
	virtual HRESULT __stdcall SetLength(ULONGLONG * length) = 0;
	virtual HRESULT __stdcall SetParams(ExtStreamParams * desc) = 0;
	virtual HRESULT __stdcall GetParams(ExtStreamParams * desc) = 0;
	virtual HRESULT __stdcall AddRange(SilentRange * range) = 0;
	virtual HRESULT __stdcall RemoveRange(SilentRange * range) = 0;
	virtual HRESULT __stdcall GetStatus(DWORD * status) = 0;
	virtual HRESULT __stdcall Poll(DWORD timeout) = 0;
	virtual HRESULT __stdcall Finish() = 0;
	virtual HRESULT __stdcall SetRunning(DWORD start) = 0;
};
extern const IID IID_IFileStream;

#endif
