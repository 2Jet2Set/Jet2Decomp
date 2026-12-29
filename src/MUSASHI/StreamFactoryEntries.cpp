/* JSRF Decompilation: MUSASHI/StreamFactoryEntries.cpp
MUSASHI, 0x00176150-0x0017669D: the class factory of the stream objects of the sound library
(vtable 0x001E3F1C) with its creation functions and entry points, see StreamFactory.hpp.

*/

#include "fold_StreamFactoryEntries.h"
#include "StreamFactory.hpp"
#include "CWave.hpp"

// The factory's constructor, defined where the factory is made (StreamFactory.cpp has why).
inline CMFile2Factory::CMFile2Factory() : outer(NULL), refCnt(1) {
}

// Address: 0x00176280
// Status: matching
// Constructs the file object (0x140 bytes) for the outer object.
HRESULT __stdcall CreateMFile2(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CMFile2 * object = new CMFile2(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x00176320
// Status: matching
// Constructs the object of the vtable 0x001E3FB0 (0x18 bytes) for the outer object.
HRESULT __stdcall CreateWindowedStream(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CWindowedStream * object = new CWindowedStream(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x001763C0
// Status: matching
// Constructs the object of the vtable 0x001E3FE4 (0x34 bytes) for the outer object.
HRESULT __stdcall CreateLoopingStream(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CLoopingStream * object = new CLoopingStream(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x00176460
// Status: matching
// Constructs the object of the vtable 0x001E4020 (0x14C bytes) for the outer object.
HRESULT __stdcall CreateFileStream(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CFileStream * object = new CFileStream(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x00176500
// Status: matching
// IClassFactory::LockServer: counts the locks (g_streamLockCount).
HRESULT __stdcall CMFile2Factory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_streamLockCount);
	} else {
		_InterlockedDecrement(&g_streamLockCount);
	}
	return S_OK;
}

// Address: 0x00176530
// Status: matching
// Hands out the class factory for its class id (DllGetClassObject).
HRESULT __stdcall GetStreamClassObject(const IID * clsid, const IID * riid, void * * out) {
	if (SameIID(clsid, &CLSID_MFile2)) {
		CMFile2Factory * factory = new CMFile2Factory;
		if (factory != NULL) {
			HRESULT hr = factory->QueryInterface(riid, out);
			factory->Release();
			return hr;
		}
		return E_OUTOFMEMORY;
	}
	return CLASS_E_CLASSNOTAVAILABLE;
}

// Address: 0x001765B0
// Status: matching
// CoCreateInstance for the class: gets the factory, creates the object and asks it for the
// interface.
HRESULT __stdcall CreateStreamInstance(const IID * clsid, IUnknown * outer, DWORD context, const IID * riid, void * * out) {
	IClassFactory * factory;
	HRESULT hr = GetStreamClassObject(clsid, &IID_IClassFactory, (void * *)&factory);
	if (hr >= 0) {
		IUnknown * object;
		hr = factory->CreateInstance(outer, *riid, (void * *)&object);
		if (hr >= 0) {
			hr = object->QueryInterface(*riid, out);
			if (object != NULL) {
				object->Release();
				object = NULL;
			}
		}
		if (factory != NULL) {
			factory->Release();
		}
	}
	return hr;
}

// Address: 0x00176630
// Status: matching
// The entry point that makes the object of the interface 0x001E3F44 (the class CFileStream)
// and initializes it with the five arguments (slot 3); the object is released again when that
// fails. A copy of OpenWave.
extern "C" HRESULT __stdcall OpenStream(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags, IFileStream * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateStreamInstance(&CLSID_MFile2, outer, 1, &IID_IFileStream, (void * *)out);
		if (hr >= 0) {
			hr = (*out)->Open(module, directory, name, size, flags);
			if (hr < 0) {
				if (*out != NULL) {
					(*out)->Release();
					*out = NULL;
				}
			}
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}

extern const IID IID_CWindowedStream;

extern const IID CLSID_MFile2;

extern LONG g_streamLockCount;

extern const IID IID_IFileStream;

extern const IID IID_CLoopingStream;

extern const IID IID_IBufferedFile;
// Address: 0x001E3F34
const IID IID_CWindowedStream = { 0x588211f4, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3F44
const IID IID_IFileStream = { 0x588211f3, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3F54
const IID IID_CLoopingStream = { 0x588211f2, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3F64
const IID IID_IBufferedFile = { 0x588211f1, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3F74
const IID CLSID_MFile2 = { 0x588211f0, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x002651B8
LONG g_streamLockCount;

