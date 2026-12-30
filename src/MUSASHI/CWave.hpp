/* JSRF Decompilation: MUSASHI/CWave.hpp
A RIFF file: CMRIFFFile is the stream of the file with the tree of its chunks, CRiffChunk one chunk, CWave a RIFF file
that holds a wave, with the format and the place of its data.
*/

#ifndef CWAVE_HPP
#define CWAVE_HPP

#include <string.h>
#include <new>
#include "ClassFactory.hpp"
#include "Controller.hpp"
#include "CMemStream.hpp"
#include "IFileStream.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

extern LONG g_riffObjectCount;          // the files, waves and chunks alive
extern const IID IID_CWave;
extern const IID IID_CRiffChunk;
extern const IID IID_CMRIFFFile;

#define FOURCC_RIFF MAKEFOURCC('R', 'I', 'F', 'F')
#define FOURCC_WAVE MAKEFOURCC('W', 'A', 'V', 'E')
#define FOURCC_fmt  MAKEFOURCC('f', 'm', 't', ' ')
#define FOURCC_data MAKEFOURCC('d', 'a', 't', 'a')
#define FOURCC_smpl MAKEFOURCC('s', 'm', 'p', 'l')
#define FOURCC_LIST MAKEFOURCC('L', 'I', 'S', 'T')

// The header of a chunk
struct ChunkInfo {
	DWORD id;            // 0x00 FOURCC_*
	DWORD size;          // 0x04 of the data; 0 until it is asked for when the chunk was changed
	DWORD type;          // 0x08 the form of a RIFF or LIST chunk
	DWORD dataOffset;      // 0x0C where the data is in the file
	DWORD unused_0x10;
};

struct CRiffChunk;

typedef std::list<CRiffChunk *> ChunkList;
typedef ChunkList::iterator ChunkIt;

typedef int (__stdcall * ChunkCallback)(CRiffChunk * chunk, DWORD param);

// A RIFF file: a stream with a tree of chunks.
struct __declspec(novtable) IMRIFFFile : IFileStream {
	virtual HRESULT __stdcall EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param) = 0;
	virtual HRESULT __stdcall FindChunk(DWORD id, DWORD flags, CRiffChunk * * out) = 0;
	virtual HRESULT __stdcall NotImplemented(DWORD a) = 0;
};

// A wave: the RIFF file whose data has a format. A sound reads its blocks from it.
struct __declspec(novtable) IWaveStream : IMRIFFFile {
	virtual HRESULT __stdcall GetFormat(WAVEFORMATEX * * format, DWORD * dataOffset, DWORD * dataLength) = 0;
};

// EnumChunks and FindChunk: at any depth, not only among the children
#define RIFF_ALL_LEVELS 1

// Make an open stream and an open wave.
extern "C" HRESULT __stdcall OpenStream(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags,
		IFileStream * * out, IUnknown * outer);
extern "C" HRESULT __stdcall OpenWave(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags,
		IWaveStream * * out, IUnknown * outer);

struct CRiffChunk {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall ReadChunk(IFileStream * stream, CRiffChunk * parent);
	virtual HRESULT __stdcall EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param) const;
	virtual HRESULT __stdcall FindChunk(DWORD id, DWORD flags, CRiffChunk * * out);
	virtual HRESULT __stdcall GetInfo(ChunkInfo * info);
	virtual HRESULT __stdcall GetParent(CRiffChunk * * out);
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);
	virtual HRESULT __stdcall GetPosition(int * position);
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags);
	virtual HRESULT __stdcall MoveChild(CRiffChunk * a, CRiffChunk * b);
	virtual HRESULT __stdcall RemoveChild(CRiffChunk * child);
	virtual ~CRiffChunk();

	CRiffChunk(IUnknown * outer);

	HRESULT __stdcall ReadChunkInfo(IFileStream * stream, ChunkInfo * info);
	HRESULT __stdcall ReadChildren(IFileStream * stream, DWORD length);

	IUnknown * outer;                  // 0x04
	ULONG refCnt;                      // 0x08
	IFileStream * stream;          // 0x0C
	CRiffChunk * parent;             // 0x10
	int position;                      // 0x14 in the data
	ChunkInfo info;                // 0x18
	ChunkList children;            // 0x2C
};

struct CMRIFFFile : IMRIFFFile {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags);
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags);
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position) {
		if (stream != NULL) {
			return stream->GetPosition(position);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall GetLength(ULONGLONG * length) {
		if (stream != NULL) {
			return stream->GetLength(length);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall GetName(char * name, DWORD size);
	virtual HRESULT __stdcall SetLength(ULONGLONG * length) {
		if (stream != NULL) {
			return stream->SetLength(length);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall SetParams(ExtStreamParams * desc);
	virtual HRESULT __stdcall GetParams(ExtStreamParams * desc);
	virtual HRESULT __stdcall AddRange(SilentRange * range);
	virtual HRESULT __stdcall RemoveRange(SilentRange * range);
	virtual HRESULT __stdcall GetStatus(DWORD * status);
	virtual HRESULT __stdcall Poll(DWORD timeout);
	virtual HRESULT __stdcall Finish();
	virtual HRESULT __stdcall SetRunning(DWORD start);
	virtual HRESULT __stdcall EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param);
	virtual HRESULT __stdcall FindChunk(DWORD id, DWORD flags, CRiffChunk * * out);
	virtual HRESULT __stdcall NotImplemented(DWORD a) { return E_NOTIMPL; }
	virtual ~CMRIFFFile();

	CMRIFFFile(IUnknown * outer);

	IUnknown * outer;                  // 0x04
	ULONG refCnt;                      // 0x08
	IFileStream * stream;          // 0x0C
	CRiffChunk * chunks;             // 0x10 the first chunk, the others are in it
	char name[0x104];                  // 0x14 of the file
};

struct CWave : IWaveStream {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags);
	virtual HRESULT __stdcall Read(void * buffer, DWORD size, DWORD * done, DWORD flags);
	virtual HRESULT __stdcall Seek(int offset, DWORD origin);
	virtual HRESULT __stdcall GetPosition(ULONGLONG * position);
	virtual HRESULT __stdcall GetLength(ULONGLONG * length);
	virtual HRESULT __stdcall GetName(char * name, DWORD size);
	virtual HRESULT __stdcall SetLength(ULONGLONG * length) {
		if (reader != NULL) {
			return reader->SetLength(length);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall SetParams(ExtStreamParams * desc) {
		if (reader != NULL) {
			return reader->SetParams(desc);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall GetParams(ExtStreamParams * desc) {
		if (reader != NULL) {
			return reader->GetParams(desc);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall AddRange(SilentRange * range) {
		if (reader != NULL) {
			return reader->AddRange(range);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall RemoveRange(SilentRange * range) {
		if (reader != NULL) {
			return reader->RemoveRange(range);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall GetStatus(DWORD * status) {
		if (reader != NULL) {
			return reader->GetStatus(status);
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall Poll(DWORD timeout);
	virtual HRESULT __stdcall Finish();
	virtual HRESULT __stdcall SetRunning(DWORD start);
	virtual HRESULT __stdcall EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param);
	virtual HRESULT __stdcall FindChunk(DWORD id, DWORD flags, CRiffChunk * * out);
	virtual HRESULT __stdcall NotImplemented(DWORD a);
	virtual HRESULT __stdcall GetFormat(WAVEFORMATEX * * format, DWORD * dataOffset, DWORD * dataLength);
	virtual ~CWave();

	CWave(IUnknown * outer);

	IUnknown * outer;                  // 0x04
	ULONG refCnt;                      // 0x08
	CMRIFFFile * reader;            // 0x0C
	WAVEFORMATEX * format;             // 0x10
	DWORD dataLength;                  // 0x14
	DWORD dataOffset;                  // 0x18
	BYTE  silence;                     // 0x1C the byte of silence
	DWORD unused_0x20;
	DWORD unused_0x24;
};

#endif
