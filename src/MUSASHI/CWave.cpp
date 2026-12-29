/* JSRF Decompilation: MUSASHI/CWave.cpp
The first functions of a RIFF file's reader; the rest is in RiffReader.cpp.
*/

#include "fold_CWave.h"
#include "CWave.hpp"

HRESULT __stdcall BuildChunkTree(CMRIFFFile * reader);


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
