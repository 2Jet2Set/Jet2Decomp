/* JSRF Decompilation: MUSASHI/CWave.cpp
MUSASHI, 0x00173010-0x001730DF: the wave file reader of the sound library; see
CWave.hpp. This file holds the first members of the file reader CMRIFFFile; the rest of the three classes
is RiffReader.cpp.

The functions of the file reader that forward to the file object (+0x0C) or to the chunk tree
(+0x10) return CO_E_NOTINITIALIZED when the pointer is not set. The chunk class keeps its children
in a std::list.
*/

#include "fold_CWave.h"
#include "CWave.hpp"

HRESULT __stdcall BuildChunkTree(CMRIFFFile * reader);

// ---- the file reader CMRIFFFile ----

// Address: 0x00173010
// Status: matching
// Slot 2, Release: the last reference deletes the object through the scalar deleting destructor.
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
// Builds the chunk tree of the reader: a chunk with no outer object reads the reader itself
// (the reader has the slots of the file object) and is kept in +0x10.
HRESULT __stdcall BuildChunkTree(CMRIFFFile * reader) {
	CRiffChunk * root = new CRiffChunk(NULL);
	if (root == NULL) {
		return E_OUTOFMEMORY;
	}
	HRESULT hr = root->ReadChunk((IFileStream *)reader, NULL);
	if (hr >= 0) {
		root->AddRef();
		reader->chunks = root;
	}
	root->Release();
	return hr;
}

// Address: 0x001E3CF0
extern const IID IID_CWave = { 0x588211a3, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3D00
extern const IID IID_CRiffChunk = { 0x588211a2, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3D10
extern const IID IID_CMRIFFFile = { 0x588211a1, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x00, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3D20
extern const IID CLSID_MRIFFFile = { 0x588211a0, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x00, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };
