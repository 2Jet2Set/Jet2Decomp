/* JSRF Decompilation: MUSASHI/CWindowedStream.hpp
A stream that shows a part of a file, the window: it can't be read or positioned outside of it. CLoopingStream has one.
*/

#ifndef CWINDOWEDSTREAM_HPP
#define CWINDOWEDSTREAM_HPP

#include "CMFile2.hpp"
#include "StreamParams.hpp"

extern const IID IID_CWindowedStream;

#include "CAsyncFile.hpp"

struct __declspec(novtable) IWindowedStream : public IBufferedFile {
	virtual HRESULT __stdcall SetWindow(WindowParams * params) = 0;
	virtual HRESULT __stdcall GetWindow(WindowParams * params) = 0;
};

struct CWindowedStream : public IWindowedStream {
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
	virtual HRESULT __stdcall GetLength(ULONGLONG * length) {
		if (inner != NULL) {
			return inner->GetLength(length);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall GetName(char * name, DWORD size) {
		if (inner != NULL) {
			return inner->GetName(name,
			size);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall SetLength(ULONGLONG * length);
	virtual HRESULT __stdcall SetWindow(WindowParams * params);
	virtual HRESULT __stdcall GetWindow(WindowParams * params);
	virtual ~CWindowedStream();

	CWindowedStream(IUnknown * outer);

	IUnknown * outer;        // 0x04
	ULONG refCnt;            // 0x08
	CAsyncFile * inner;      // 0x0C the file
	DWORD start;             // 0x10 of the window
	DWORD end;               // 0x14
};

#endif
