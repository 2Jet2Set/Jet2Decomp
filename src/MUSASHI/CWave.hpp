/* JSRF Decompilation: MUSASHI/CWave.hpp
Declarations for CWave.cpp (MUSASHI, from 0x00173010): the wave file reader of the sound
library. Three COM style classes that were made for each other:

  CWave (vtable 0x001E3D88, 23 slots) the wave: it parses a RIFF WAVE through a file
               reader, keeps the WAVEFORMATEX, the position and length of the data chunk and
               the byte that fills silence, and forwards the transport slots to its reader;
  CMRIFFFile (vtable 0x001E3D30, 22 slots) the file reader: wraps a file object (+0x0C, made by
               OpenStream) and the tree of RIFF chunks (+0x10) built from it;
  CRiffChunk (vtable 0x001E3DE4, 14 slots) one RIFF chunk: header, parent, read position and the
               list of child chunks.

The methods are __stdcall members (the object is the first stack argument). The classes declare
every slot in order so that the compiler emits the vtables; the slots of the file reader that
point at the shared forwarding bodies (0x001773A0 and the like, one body for the folded
copies) are inline functions here with that body, or defined in RiffReader.cpp where the
fold needs them to come out.
*/

#ifndef CWAVE_HPP
#define CWAVE_HPP

#include <string.h>
#include <new>
#include "ClassFactory.hpp"
#include "Controller.hpp"
#include "CMemStream.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

extern LONG g_riffObjectCount;          // [.data] the number of reader, wave and chunk objects alive
extern const IID IID_CWave;     // the interface id of the wave (CWave)
extern const IID IID_CRiffChunk;     // the interface id of the chunk (CRiffChunk)
extern const IID IID_CMRIFFFile;    // the interface id of the file reader (CMRIFFFile)
extern const IID IID_IFileStream;     // a second interface id of the file reader and the wave

#define FOURCC_RIFF MAKEFOURCC('R', 'I', 'F', 'F')
#define FOURCC_WAVE MAKEFOURCC('W', 'A', 'V', 'E')
#define FOURCC_fmt  MAKEFOURCC('f', 'm', 't', ' ')
#define FOURCC_data MAKEFOURCC('d', 'a', 't', 'a')
#define FOURCC_smpl MAKEFOURCC('s', 'm', 'p', 'l')
#define FOURCC_LIST MAKEFOURCC('L', 'I', 'S', 'T')

// The header of a chunk (0x14 bytes at +0x18 of the chunk, as getinfo hands it out).
struct ChunkInfo {
	DWORD id;            // 0x00 the four character code
	DWORD size;          // 0x04 the size of the data (computed from the children when it is 0)
	DWORD type;          // 0x08 the form type of a RIFF or LIST chunk
	DWORD dataOffset;      // 0x0C the position of the stream after the header (the wave's data offset)
	DWORD unused_0x10;      // 0x10
};

// What the file object of OpenStream, the RIFF file and the wave have in common (0x001E3F44).
struct __declspec(novtable) IFileStream {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject) = 0;
	virtual ULONG __stdcall AddRef() = 0;
	virtual ULONG __stdcall Release() = 0;
	// opens a file of the directory, a buffer (the name) of the size, or a resource of the module, by the low bits of flags
	virtual HRESULT __stdcall Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags) = 0;
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags) = 0;   // 0x10 read
	virtual HRESULT __stdcall Seek(int offset, DWORD origin) = 0;                              // 0x14 seek
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position) = 0;                                   // 0x18
	virtual HRESULT __stdcall GetLength(ULONGLONG * length) = 0;                                     // 0x1C
	virtual HRESULT __stdcall GetName(char * name, DWORD size) = 0;                                // 0x20
	virtual HRESULT __stdcall SetLength(ULONGLONG * length) = 0;                                                // 0x24
	virtual HRESULT __stdcall SetParams(ExtStreamParams * desc) = 0;                                      // 0x28
	virtual HRESULT __stdcall GetParams(ExtStreamParams * desc) = 0;                                      // 0x2C
	virtual HRESULT __stdcall AddRange(SilentRange * range) = 0;                                      // 0x30
	virtual HRESULT __stdcall RemoveRange(SilentRange * range) = 0;                                   // 0x34
	virtual HRESULT __stdcall GetStatus(DWORD * status) = 0;                                          // 0x38
	virtual HRESULT __stdcall Poll(DWORD timeout) = 0;                                                // 0x3C
	virtual HRESULT __stdcall Finish() = 0;                                                       // 0x40
	virtual HRESULT __stdcall SetRunning(DWORD start) = 0;                                            // 0x44
};

struct CRiffChunk;

typedef std::list<CRiffChunk *> ChunkList;
typedef ChunkList::iterator ChunkIt;

typedef int (__stdcall * ChunkCallback)(CRiffChunk * chunk, DWORD param);

// A RIFF file (0x001E3D10): a stream with a tree of chunks.
struct __declspec(novtable) IMRIFFFile : IFileStream {
	virtual HRESULT __stdcall EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param) = 0;   // 0x48
	virtual HRESULT __stdcall FindChunk(DWORD id, DWORD flags, CRiffChunk * * out) = 0;                 // 0x4C
	virtual HRESULT __stdcall NotImplemented(DWORD a) = 0;                                             // 0x50
};

// A wave (0x001E3CF0): the RIFF file whose data has a format. A sound reads its blocks from it.
struct __declspec(novtable) IWaveStream : IMRIFFFile {
	virtual HRESULT __stdcall GetFormat(WAVEFORMATEX * * format, DWORD * dataOffset, DWORD * dataLength) = 0;   // 0x54
};

// The entry points that make an open file object and an open wave.
extern "C" HRESULT __stdcall OpenStream(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags, IFileStream * * out, IUnknown * outer);
extern "C" HRESULT __stdcall OpenWave(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags, IWaveStream * * out, IUnknown * outer);

// A RIFF chunk. The children are kept in the list at +0x2C.
struct CRiffChunk {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // slot 0 QueryInterface
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }   // shared body 0x00177FE0
	virtual ULONG __stdcall Release();                                      // slot 2 Release
	virtual HRESULT __stdcall ReadChunk(IFileStream * stream, CRiffChunk * parent);   // slot 3
	virtual HRESULT __stdcall EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param) const;   // slot 4
	virtual HRESULT __stdcall FindChunk(DWORD id, DWORD flags, CRiffChunk * * out);   // slot 5
	virtual HRESULT __stdcall GetInfo(ChunkInfo * info);                // slot 6
	virtual HRESULT __stdcall GetParent(CRiffChunk * * out);                // slot 7
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);            // slot 8
	virtual HRESULT __stdcall GetPosition(int * position);                      // slot 9
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags);   // slot 10
	virtual HRESULT __stdcall MoveChild(CRiffChunk * a, CRiffChunk * b);                    // slot 11
	virtual HRESULT __stdcall RemoveChild(CRiffChunk * child);                // slot 12
	virtual ~CRiffChunk();                                                     // slot 13: 0x00174440 scalar deleting destructor

	CRiffChunk(IUnknown * outer);                                              // 0x00174310

	HRESULT __stdcall ReadChunkInfo(IFileStream * stream, ChunkInfo * info);
	HRESULT __stdcall ReadChildren(IFileStream * stream, DWORD length);   // 0x00174550 reads the children

	IUnknown * outer;                  // 0x04
	ULONG refCnt;                      // 0x08
	IFileStream * stream;          // 0x0C
	CRiffChunk * parent;             // 0x10
	int position;                      // 0x14 the read position in the data
	ChunkInfo info;                // 0x18
	ChunkList children;            // 0x2C
};

// The file reader. Its slots forward to the file object (+0x0C) and the chunk tree (+0x10).
struct CMRIFFFile {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);  // slot 0 QueryInterface
	virtual ULONG __stdcall AddRef();                                    // folded into 0x00177FE0
	virtual ULONG __stdcall Release();                                      // slot 2 Release, not in this unit
	virtual HRESULT __stdcall Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags);   // slot 3
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags);   // slot 4
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);        // folded into 0x001773A0
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position) { if (stream != NULL) return stream->GetPosition(position); return CO_E_NOTINITIALIZED; }   // 0x001773C0
	virtual HRESULT __stdcall GetLength(ULONGLONG * length) { if (stream != NULL) return stream->GetLength(length); return CO_E_NOTINITIALIZED; }   // 0x001773E0
	virtual HRESULT __stdcall GetName(char * name, DWORD size);             // slot 8
	virtual HRESULT __stdcall SetLength(ULONGLONG * length) { if (stream != NULL) return stream->SetLength(length); return CO_E_NOTINITIALIZED; }   // 0x001775E0
	virtual HRESULT __stdcall SetParams(ExtStreamParams * desc);                   // slot 10
	virtual HRESULT __stdcall GetParams(ExtStreamParams * desc);                   // slot 11
	virtual HRESULT __stdcall AddRange(SilentRange * range);                   // slot 12
	virtual HRESULT __stdcall RemoveRange(SilentRange * range);                             // slot 13
	virtual HRESULT __stdcall GetStatus(DWORD * status);                             // slot 14
	virtual HRESULT __stdcall Poll(DWORD timeout);                             // slot 15
	virtual HRESULT __stdcall Finish();                                    // slot 16
	virtual HRESULT __stdcall SetRunning(DWORD start);                             // slot 17
	virtual HRESULT __stdcall EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param);   // slot 18
	virtual HRESULT __stdcall FindChunk(DWORD id, DWORD flags, CRiffChunk * * out);   // slot 19
	virtual HRESULT __stdcall NotImplemented(DWORD a) { return E_NOTIMPL; }            // 0x001504B0
	virtual ~CMRIFFFile();                                                    // slot 21: 0x00173420 scalar deleting destructor

	CMRIFFFile(IUnknown * outer);                                             // 0x00173440

	IUnknown * outer;                  // 0x04
	ULONG refCnt;                      // 0x08
	IFileStream * stream;          // 0x0C
	CRiffChunk * chunks;             // 0x10 the root of the chunk tree
	char name[0x104];                  // 0x14 the name of the file
};

// The wave.
struct CWave {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);  // slot 0 QueryInterface
	virtual ULONG __stdcall AddRef();                                    // folded into 0x00177FE0
	virtual ULONG __stdcall Release();                                      // slot 2 Release
	virtual HRESULT __stdcall Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags);   // slot 3
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags);   // slot 4
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);        // folded into 0x001773A0
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position);           // folded into 0x001773C0
	virtual HRESULT __stdcall GetLength(ULONGLONG * length);             // folded into 0x001773E0
	virtual HRESULT __stdcall GetName(char * name, DWORD size);        // folded into 0x00177400
	virtual HRESULT __stdcall SetLength(ULONGLONG * length) { if (reader != NULL) return reader->SetLength(length); return CO_E_NOTINITIALIZED; }   // 0x001775E0
	virtual HRESULT __stdcall SetParams(ExtStreamParams * desc) { if (reader != NULL) return reader->SetParams(desc); return CO_E_NOTINITIALIZED; }   // 0x00173210
	virtual HRESULT __stdcall GetParams(ExtStreamParams * desc) { if (reader != NULL) return reader->GetParams(desc); return CO_E_NOTINITIALIZED; }   // 0x00173230
	virtual HRESULT __stdcall AddRange(SilentRange * range) { if (reader != NULL) return reader->AddRange(range); return CO_E_NOTINITIALIZED; }   // 0x00173250
	virtual HRESULT __stdcall RemoveRange(SilentRange * range) { if (reader != NULL) return reader->RemoveRange(range); return CO_E_NOTINITIALIZED; }   // 0x00173270
	virtual HRESULT __stdcall GetStatus(DWORD * status) { if (reader != NULL) return reader->GetStatus(status); return CO_E_NOTINITIALIZED; }   // 0x00173290
	virtual HRESULT __stdcall Poll(DWORD timeout);                        // folded into 0x001732B0
	virtual HRESULT __stdcall Finish();                               // folded into 0x001732D0
	virtual HRESULT __stdcall SetRunning(DWORD start);                        // folded into 0x001732F0
	virtual HRESULT __stdcall EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param);   // slot 18
	virtual HRESULT __stdcall FindChunk(DWORD id, DWORD flags, CRiffChunk * * out);   // slot 19
	virtual HRESULT __stdcall NotImplemented(DWORD a);                             // slot 20
	virtual HRESULT __stdcall GetFormat(WAVEFORMATEX * * format, DWORD * dataOffset, DWORD * dataLength);   // slot 21
	virtual ~CWave();                                                     // slot 22: 0x00173B10 scalar deleting destructor

	CWave(IUnknown * outer);                                              // 0x00173B30

	IUnknown * outer;                  // 0x04
	ULONG refCnt;                      // 0x08
	CMRIFFFile * reader;            // 0x0C
	WAVEFORMATEX * format;             // 0x10
	DWORD dataLength;                  // 0x14
	DWORD dataOffset;                  // 0x18
	BYTE  silence;                     // 0x1C the byte that fills silence (0x80 for 8 bit PCM)
	DWORD unused_0x20;                 // 0x20
	DWORD unused_0x24;                 // 0x24
};

extern LONG g_memStreamLockCount;          // [.data] the number of locks of the class factory CMemStreamFactory
extern const IID IID_IMemoryStream;     // the interface id of CMemStream
extern const IID CLSID_MemStream;        // the class id of CMemStream

// ---- the class factory CMemStreamFactory (vtable 0x001E3E80) ----

struct CMemStreamFactory {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x00179350, not defined here
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release() {                                         // 0x001664D0, the one body of every class factory
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall CreateInstance(IUnknown * outer, const IID * riid, void * * out);   // CreateInstance
	virtual HRESULT __stdcall LockServer(BOOL lock);                          // LockServer
	virtual ~CMemStreamFactory();                                                    // 0x00174960 scalar deleting destructor

	CMemStreamFactory();

	IUnknown * outer;
	ULONG refCnt;
};

HRESULT __stdcall CreateMemStream(IUnknown * outer, IUnknown * * out);
HRESULT __stdcall GetMemStreamClassObject(const IID * clsid, const IID * riid, void * * ppv);
HRESULT __stdcall CreateMemStreamInstance(const IID * clsid, IUnknown * outer, DWORD context, const IID * riid, void * * ppv);

#endif
