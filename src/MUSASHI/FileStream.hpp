/* JSRF Decompilation: MUSASHI/FileStream.hpp
Declarations for FileStream.cpp (MUSASHI, from 0x00178000): the stream object of the sound
library, vtable 0x001E4020 (19 slots), the class the class factory CMFile2Factory makes for the
interface 0x001E3F44 and the file reader of CWave (CMRIFFFile) reads its data through.
OpenStream (StreamFactory.cpp) makes it.

The slots are those of IFileStream (CWave.hpp): open (slot 3), read, seek, position,
length, name, and so on. The object passes every call on to one of two inner streams: a memory
stream (IMemoryStream of CMemStream, +0x0C, made by CreateMemStreamFromBuffer from a buffer) or a file stream
(CLoopingStream, +0x10, opened with a path). A read that carries the flag 0x20
is asynchronous: it records the request (+0x24 to +0x34) and resumes a thread (+0x14) whose
callback (0x00178280) calls ReadNextChunk, which reads one chunk (+0x38 bytes) per tick and signals
the event objects +0x18 and +0x1C when it is done.
*/

#ifndef FILESTREAM_HPP
#define FILESTREAM_HPP

#include "ClassFactory.hpp"
#include "CMemStream.hpp"
#include "CAlertableThread.hpp"

#define HRESULT_BUSY 0x800700AAL

extern LONG g_streamObjectCount;          // [.data] the number of stream objects alive (all classes of the factory)
extern const IID IID_IFileStream;     // the interface id of the stream

struct CFileStream;

// The looping stream the factories of this library make
#include "LoopingStream.hpp"

// What the stream was opened with (0x10C bytes at +0x40): the size of the block, the mode and a
// path, or, for a memory stream, the buffer and its size.
struct OpenDesc {
	DWORD size;            // 0x00 0x10C
	DWORD mode;            // 0x04 2 memory, 4 file; bit 3 (8) starts the thread, bit 4 (0x10) unknown
	union {
		char path[0x104];  // 0x08
		struct {
			void * buffer; // 0x08
			DWORD length;  // 0x0C
		};
	};
};

HRESULT __stdcall CreateMemStreamFromBuffer(void * buffer, DWORD length, IMemoryStream * * out, IUnknown * outer);

// The stream object. Members are __stdcall (the object is the first stack argument).
struct CFileStream {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x001787A0
	virtual ULONG __stdcall AddRef();                                                    // 0x00177FE0, the first function of the object
	virtual ULONG __stdcall Release() {                                                  // shared body 0x0015FD40
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			if (this != NULL) {
				delete this;
			}
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags);   // slot 3: open
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags);   // slot 4: read
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);           // slot 5
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position);               // slot 6
	virtual HRESULT __stdcall GetLength(ULONGLONG * length);                 // slot 7
	virtual HRESULT __stdcall GetName(char * name, DWORD size);            // slot 8
	virtual HRESULT __stdcall SetLength(ULONGLONG * length);                 // slot 9
	virtual HRESULT __stdcall SetParams(ExtStreamParams * desc);                  // slot 10
	virtual HRESULT __stdcall GetParams(ExtStreamParams * desc);                  // slot 11
	virtual HRESULT __stdcall AddRange(SilentRange * range);                  // slot 12
	virtual HRESULT __stdcall RemoveRange(SilentRange * range);              // slot 13
	virtual HRESULT __stdcall GetStatus(DWORD * status);                     // slot 14
	virtual HRESULT __stdcall Poll(DWORD timeout);                      // slot 15
	virtual HRESULT __stdcall Finish();                                   // slot 16
	virtual HRESULT __stdcall SetRunning(DWORD start);                        // slot 17
	virtual ~CFileStream();                                                    // slot 18: 0x00178BF0 scalar deleting destructor

	CFileStream(IUnknown * outer);                                             // 0x00178B70

	void ReleaseInnerObjects();                                                        // releases the inner objects
	HRESULT __stdcall ReadNextChunk();                                           // reads the next chunk of an asynchronous request
	HRESULT __stdcall CreateInner();                                           // starts: makes the inner stream and the sync objects

	IUnknown * outer;          // 0x04
	ULONG refCnt;              // 0x08
	IMemoryStream * memStream;   // 0x0C
	CLoopingStream * fileStream; // 0x10
	CAlertableThread * readThread; // 0x14 reads the chunks of an asynchronous request
	CEventGroup * doneEvent;   // 0x18 set when a request is done
	CEventGroup * busyEvent;   // 0x1C set while one runs
	CEventGroup * finishEvent; // 0x20
	BYTE * requestBuffer;      // 0x24 the destination of the asynchronous read
	DWORD requestSize;         // 0x28
	DWORD * requestDone;       // 0x2C
	DWORD requestFlags;        // 0x30
	DWORD requestPosition;     // 0x34 how much has been read
	DWORD chunkSize;           // 0x38 0x800
	DWORD period;              // 0x3C 100
	OpenDesc desc;         // 0x40
};

#endif
