// CompileFlags: /Ogityb2 /GF /GX /Gy
/* JSRF Decompilation: MUSASHI/RiffFileFactory.cpp
CMRIFFFileFactory, 0x00172C70-0x00172FA0.
*/

#include "fold_RiffFileFactory.h"
#include "CStreamSound.hpp"

// Address: 0x00172C70
// Status: matching
// The scalar deleting destructor, with this destructor expanded in it.
CMRIFFFileFactory::~CMRIFFFileFactory() {
}

// Address: 0x00172C90
// Status: matching
// IClassFactory::CreateInstance: the two objects of the library for their own interface ids
// (and IUnknown for the first), nothing else.
HRESULT __stdcall CMRIFFFileFactory::CreateInstance(IUnknown * outer, const IID * riid, void * * out) {
	if (SameIID(riid, &IID_IUnknown) || SameIID(riid, &IID_CMRIFFFile)) {
		return CreateRiffFile(outer, (IUnknown * *)out);
	}
	if (SameIID(riid, &IID_CWave)) {
		return CreateWave(outer, (IUnknown * *)out);
	}
	*out = NULL;
	return E_NOINTERFACE;
}

// The names the factory's class goes by; no code reads them. Their strings lie ahead of the factory's vtable.

// Address: 0x0022EBE4
const char * g_riffProgIds[3] = { "MRIFFFile", "MUSASHI.MRIFFFile", "MUSASHI.MRIFFFile.1" };
