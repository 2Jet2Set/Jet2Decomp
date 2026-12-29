/* JSRF Decompilation: MUSASHI/IFileStream.hpp
The interface of the sound library's streams: CFileStream, which OpenStream makes, the RIFF file CMRIFFFile and the
wave CWave. */

#ifndef IFILESTREAM_HPP
#define IFILESTREAM_HPP

#include <xtl.h>
#include "StreamParams.hpp"

struct SilentRange;

// What the file object of OpenStream, the RIFF file and the wave have in common (0x001E3F44).
struct __declspec(novtable) IFileStream {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject) = 0;
	virtual ULONG __stdcall AddRef() = 0;
	virtual ULONG __stdcall Release() = 0;
	// opens a file of the directory, a buffer (the name) of the size, or a resource of the module, by the low bits of flags
	virtual HRESULT __stdcall Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags) = 0;
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags) = 0;   // 0x10 read
	virtual HRESULT __stdcall Seek(int offset, DWORD origin) = 0;   // 0x14 seek
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position) = 0;   // 0x18
	virtual HRESULT __stdcall GetLength(ULONGLONG * length) = 0;   // 0x1C
	virtual HRESULT __stdcall GetName(char * name, DWORD size) = 0;   // 0x20
	virtual HRESULT __stdcall SetLength(ULONGLONG * length) = 0;   // 0x24
	virtual HRESULT __stdcall SetParams(ExtStreamParams * desc) = 0;   // 0x28
	virtual HRESULT __stdcall GetParams(ExtStreamParams * desc) = 0;   // 0x2C
	virtual HRESULT __stdcall AddRange(SilentRange * range) = 0;   // 0x30
	virtual HRESULT __stdcall RemoveRange(SilentRange * range) = 0;   // 0x34
	virtual HRESULT __stdcall GetStatus(DWORD * status) = 0;   // 0x38
	virtual HRESULT __stdcall Poll(DWORD timeout) = 0;   // 0x3C
	virtual HRESULT __stdcall Finish() = 0;   // 0x40
	virtual HRESULT __stdcall SetRunning(DWORD start) = 0;   // 0x44
};
extern const IID IID_IFileStream;

#endif
