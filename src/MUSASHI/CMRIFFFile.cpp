/* JSRF Decompilation: MUSASHI/CMRIFFFile.cpp
A RIFF file: the stream of the file, and the tree of its chunks, which is read when it is opened. What a stream does goes
to the file's.
*/

#include "fold_CMRIFFFile.h"
#include "CWave.hpp"

// Address: 0x001E3CF0
extern const IID IID_CWave = { 0x588211a3, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3D00
extern const IID IID_CRiffChunk = { 0x588211a2, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3D10
extern const IID IID_CMRIFFFile = { 0x588211a1, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x00, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3D20
extern const IID CLSID_MRIFFFile = { 0x588211a0, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x00, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x002651A4
LONG g_riffObjectCount = 0;

// LockServer counts in g_riffLockCount; nothing uses this one.
// Address: 0x002651A8
LONG g_riffServerLocks = 0;

HRESULT __stdcall BuildChunkTree(CMRIFFFile * reader);

// Address: 0x00173440
// Status: matching
CMRIFFFile::CMRIFFFile(IUnknown * outer) : outer(outer), refCnt(1), stream(NULL), chunks(NULL) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_riffObjectCount);
}

ULONG __stdcall CMRIFFFile::AddRef() {
	return _InterlockedIncrement((long *)&this->refCnt);
}

// Address: 0x00173010
// Status: matching
ULONG __stdcall CMRIFFFile::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		if (this != NULL) {
			delete this;
		}
		return 0;
	}
	return this->refCnt;
}

// Address: 0x00173040
// Status: matching
// Reads the file's chunks, through the reader itself.
HRESULT __stdcall BuildChunkTree(CMRIFFFile * reader) {
	CRiffChunk * root = new CRiffChunk(NULL);
	if (root == NULL) {
		return E_OUTOFMEMORY;
	}
	HRESULT hr = root->ReadChunk(reader, NULL);
	if (hr >= 0) {
		root->AddRef();
		reader->chunks = root;
	}
	root->Release();
	return hr;
}

// Address: 0x001730E0
// Status: matching
// Opens the file and reads its chunks.
HRESULT __stdcall CMRIFFFile::Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags) {
	HRESULT hr;
	if (this->stream != NULL) {
		return CO_E_ALREADYINITIALIZED;
	}
	hr = OpenStream(module, directory, name, size, flags, &this->stream, NULL);
	if (hr < 0) {
		return hr;
	} else {
		hr = this->stream->GetName(this->name, sizeof(this->name));
		if (hr >= 0) {
			hr = BuildChunkTree(this);
		}
		if (hr < 0 && this->stream != NULL) {
			this->stream->Release();
			this->stream = NULL;
			return hr;
		}
		return hr;
	}
}

// Address: 0x00173160
// Status: matching
HRESULT __stdcall CMRIFFFile::EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param) {
	if (this->chunks != NULL) {
		return this->chunks->EnumChunks(id, flags, callback, param);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173180
// Status: matching
HRESULT __stdcall CMRIFFFile::FindChunk(DWORD id, DWORD flags, CRiffChunk * * out) {
	if (this->chunks != NULL) {
		return this->chunks->FindChunk(id, flags, out);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001731A0
// Status: matching
HRESULT __stdcall CMRIFFFile::Read(void * buffer, DWORD size, DWORD * done, DWORD flags) {
	if (this->stream != NULL) {
		return this->stream->Read(buffer, size, done, flags);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001731C0
// Status: matching
HRESULT __stdcall CMRIFFFile::GetName(char * name, DWORD size) {
	if (this->stream != NULL) {
		if (name != NULL && size != 0) {
			strncpy(name, this->name, size);
			name[size - 1] = 0;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173210
// Status: matching
HRESULT __stdcall CMRIFFFile::SetParams(ExtStreamParams * desc) {
	if (this->stream != NULL) {
		return this->stream->SetParams(desc);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173230
// Status: matching
HRESULT __stdcall CMRIFFFile::GetParams(ExtStreamParams * desc) {
	if (this->stream != NULL) {
		return this->stream->GetParams(desc);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173250
// Status: matching
HRESULT __stdcall CMRIFFFile::AddRange(SilentRange * range) {
	if (this->stream != NULL) {
		return this->stream->AddRange(range);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173270
// Status: matching
HRESULT __stdcall CMRIFFFile::RemoveRange(SilentRange * range) {
	if (this->stream != NULL) {
		return this->stream->RemoveRange(range);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173290
// Status: matching
HRESULT __stdcall CMRIFFFile::GetStatus(DWORD * status) {
	if (this->stream != NULL) {
		return this->stream->GetStatus(status);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001732B0
// Status: matching
HRESULT __stdcall CMRIFFFile::Poll(DWORD timeout) {
	if (this->stream != NULL) {
		return this->stream->Poll(timeout);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001732D0
// Status: matching
HRESULT __stdcall CMRIFFFile::Finish() {
	if (this->stream != NULL) {
		return this->stream->Finish();
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001732F0
// Status: matching
HRESULT __stdcall CMRIFFFile::SetRunning(DWORD start) {
	if (this->stream != NULL) {
		return this->stream->SetRunning(start);
	}
	return CO_E_NOTINITIALIZED;
}

HRESULT __stdcall CMRIFFFile::Seek(int offset, DWORD origin) {
	if (this->stream != NULL) {
		return this->stream->Seek(offset, origin);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173370
// Status: matching
inline HRESULT __stdcall CMRIFFFile::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CMRIFFFile) || IsSameIID(riid, IID_IFileStream)) {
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

// Address: 0x00173420
// Status: matching

// Address: 0x00173310
// Status: matching
CMRIFFFile::~CMRIFFFile() {
	if (this->chunks != NULL) {
		this->chunks->Release();
		this->chunks = NULL;
	}
	if (this->stream != NULL) {
		this->stream->Release();
		this->stream = NULL;
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_riffObjectCount);
}
