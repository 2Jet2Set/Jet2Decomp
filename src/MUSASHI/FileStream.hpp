/* JSRF Decompilation: MUSASHI/FileStream.hpp
The stream of the sound library: a buffer in memory or a file, which it reads at once or, with XMO_STREAM, a chunk at a time
in a thread of its own. CMFile2Factory and OpenStream (StreamFactory.cpp) make it.
*/

#ifndef FILESTREAM_HPP
#define FILESTREAM_HPP

#include "ClassFactory.hpp"
#include "CMemStream.hpp"
#include "IFileStream.hpp"
#include "CAlertableThread.hpp"

#define HRESULT_BUSY 0x800700AAL

extern LONG g_streamObjectCount;          // the streams alive, of every class of the factory

struct CFileStream;

#include "LoopingStream.hpp"

// What the stream was opened with: a path, or a buffer and its size
struct OpenDesc {
	DWORD size;            // 0x00
	DWORD mode;            // 0x04 STREAM_OPEN_*
	union {
		char path[0x104];  // 0x08
		struct {
			void * buffer; // 0x08
			DWORD length;  // 0x0C
		};
	};
};

HRESULT __stdcall CreateMemStreamFromBuffer(void * buffer, DWORD length, IMemoryStream * * out, IUnknown * outer);

struct CFileStream : public IFileStream {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			if (this != NULL) {
				delete this;
			}
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags);
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags);
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position);
	virtual HRESULT __stdcall GetLength(ULONGLONG * length);
	virtual HRESULT __stdcall GetName(char * name, DWORD size);
	virtual HRESULT __stdcall SetLength(ULONGLONG * length);
	virtual HRESULT __stdcall SetParams(ExtStreamParams * desc);
	virtual HRESULT __stdcall GetParams(ExtStreamParams * desc);
	virtual HRESULT __stdcall AddRange(SilentRange * range);
	virtual HRESULT __stdcall RemoveRange(SilentRange * range);
	virtual HRESULT __stdcall GetStatus(DWORD * status);
	virtual HRESULT __stdcall Poll(DWORD timeout);
	virtual HRESULT __stdcall Finish();
	virtual HRESULT __stdcall SetRunning(DWORD start);
	virtual ~CFileStream();

	CFileStream(IUnknown * outer);

	void ReleaseInnerObjects();
	HRESULT __stdcall ReadNextChunk();
	HRESULT __stdcall CreateInner();

	IUnknown * outer;          // 0x04
	ULONG refCnt;              // 0x08
	IMemoryStream * memStream;   // 0x0C
	CLoopingStream * fileStream; // 0x10
	CAlertableThread * readThread; // 0x14
	CEventGroup * doneEvent;   // 0x18 the request is done
	CEventGroup * busyEvent;   // 0x1C a request runs
	CEventGroup * finishEvent; // 0x20
	BYTE * requestBuffer;      // 0x24 of the request that the thread reads
	DWORD requestSize;         // 0x28
	DWORD * requestDone;       // 0x2C
	DWORD requestFlags;        // 0x30
	DWORD requestPosition;     // 0x34 how much of it has been read
	DWORD chunkSize;           // 0x38 the most that a step of the thread reads, 0 for all of the request
	DWORD period;              // 0x3C kept and given back, no code uses it
	OpenDesc desc;         // 0x40
};

#endif
