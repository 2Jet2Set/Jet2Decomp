/* JSRF Decompilation: MUSASHI/CAsyncFile.hpp
CMFile2 with overlapped reads: the members of CMFile2 and what a read in progress needs. */

#ifndef CASYNCFILE_HPP
#define CASYNCFILE_HPP

#include "CMFile2.hpp"

struct CEventGroup;

#pragma pack(push, 4)
struct __declspec(novtable) IAsyncFile {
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

struct CAsyncFile : public IAsyncFile {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) {
		HRESULT hr;
		if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IBufferedFile)) {
			*ppvObject = this;
			this->AddRef();
			hr = S_OK;
		} else if (this->outer != NULL) {
			hr = this->outer->QueryInterface(riid, ppvObject);
		} else {
			*ppvObject = NULL;
			hr = E_NOINTERFACE;
		}
		return hr;
	}
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall Open(const char * path);
	virtual HRESULT __stdcall Read(void * buffer, DWORD count, DWORD * done, DWORD flags);
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position);
	virtual HRESULT __stdcall GetLength(ULONGLONG * length);
	virtual HRESULT __stdcall GetName(char * name, DWORD size);
	virtual HRESULT __stdcall SetLength(ULONGLONG * length);
	virtual ~CAsyncFile();

	CAsyncFile(IUnknown * outer);
	HRESULT __stdcall ReadOverlapped(ULONGLONG * start, void * buffer, DWORD count, DWORD * done);

	IUnknown * outer;        // 0x04
	ULONG refCnt;            // 0x08
	HANDLE file;             // 0x0C
	Offset64 size;       // 0x10
	Offset64 position;   // 0x18
	BYTE * buffer;           // 0x20
	DWORD blockSize;         // 0x24
	Offset64 blockStart; // 0x28
	Offset64 blockEnd;   // 0x30
	char path[0x104];        // 0x38
	DWORD transferred;       // 0x13C the bytes of the last read
	CEventGroup * event;      // 0x140 set when a read is done
	OVERLAPPED overlapped;   // 0x144
};
#pragma pack(pop)

#endif
