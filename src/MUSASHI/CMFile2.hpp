/* JSRF Decompilation: MUSASHI/CMFile2.hpp
A file of the title as the streams of the library read it: opened for reading only, read through a buffer of one block.
*/

#ifndef CMFILE2_HPP
#define CMFILE2_HPP

#include <string.h>
#include "ClassFactory.hpp"
#include "StreamParams.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

extern LONG g_streamObjectCount;          // the files and streams alive
extern const IID IID_IBufferedFile;

// An offset in a file, whole or as its two halves
union Offset64 {
	ULONGLONG value;
	struct {
		DWORD low;
		DWORD high;
	};
};

#pragma pack(push, 4)
struct __declspec(novtable) IBufferedFile {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG __stdcall AddRef() = 0;
	virtual ULONG __stdcall Release() = 0;
	virtual HRESULT __stdcall Open(const char * path) = 0;
	virtual HRESULT __stdcall Read(void * buffer, DWORD count, DWORD * done, DWORD flags) = 0;
	virtual HRESULT __stdcall Seek(int offset, DWORD origin) = 0;
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position) = 0;
	virtual HRESULT __stdcall GetLength(ULONGLONG * length) = 0;
	virtual HRESULT __stdcall GetName(char * name, DWORD size) = 0;
	virtual HRESULT __stdcall SetLength(ULONGLONG * length) = 0;
};

struct CMFile2 : public IBufferedFile {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall Open(const char * path);
	virtual HRESULT __stdcall Read(void * buffer, DWORD count, DWORD * done, DWORD flags);
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position);
	virtual HRESULT __stdcall GetLength(ULONGLONG * length);
	virtual HRESULT __stdcall GetName(char * name, DWORD size);
	virtual HRESULT __stdcall SetLength(ULONGLONG * length);
	virtual ~CMFile2();

	CMFile2(IUnknown * outer);

	IUnknown * outer;        // 0x04
	ULONG refCnt;            // 0x08
	HANDLE file;             // 0x0C INVALID_HANDLE_VALUE before Open
	Offset64 size;       // 0x10
	Offset64 position;   // 0x18
	BYTE * buffer;           // 0x20 one block of the file
	DWORD blockSize;         // 0x24
	Offset64 blockStart; // 0x28 where the file has it
	Offset64 blockEnd;   // 0x30 behind its last byte, 0 while it is empty
	char path[0x104];        // 0x38
	DWORD unused_0x13C;         // 0x13C
};
#pragma pack(pop)

#endif
