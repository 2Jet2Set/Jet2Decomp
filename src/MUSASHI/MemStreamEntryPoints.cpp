/* JSRF Decompilation: MUSASHI/MemStreamEntryPoints.cpp
CMemStreamFactory, 0x00174960-0x00174BC0.
*/

#include "fold_MemStreamEntryPoints.h"
#include "unwind_MemStreamEntryPoints.h"
#include "CWave.hpp"

// The factory's constructor, defined where the factory is made (MemStreamFactory.cpp has why).
inline CMemStreamFactory::CMemStreamFactory() : outer(NULL), refCnt(1) {
}

// Address: 0x001749F0
// Status: matching
// Constructs the object CMemStream (0x78 bytes) for the outer object.
HRESULT __stdcall CreateMemStream(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CMemStream * object = new CMemStream(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x00174A90
// Status: matching
// IClassFactory::LockServer: counts the locks (g_memStreamLockCount).
HRESULT __stdcall CMemStreamFactory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_memStreamLockCount);
	} else {
		_InterlockedDecrement(&g_memStreamLockCount);
	}
	return S_OK;
}

// ---- the entry points of the memory stream ----

// Address: 0x00174AC0
// Status: matching
// DllGetClassObject: the class factory of the memory stream.
HRESULT __stdcall GetMemStreamClassObject(const IID * clsid, const IID * riid, void * * ppv) {
	if (SameIID(clsid, &CLSID_MemStream)) {
		CMemStreamFactory * factory = new CMemStreamFactory;
		if (factory != NULL) {
			HRESULT hr = factory->QueryInterface(riid, ppv);
			factory->Release();
			return hr;
		}
		return E_OUTOFMEMORY;
	}
	return CLASS_E_CLASSNOTAVAILABLE;
}

// Address: 0x00174B40
// Status: matching
// CoCreateInstance for the memory stream: gets the class factory, makes the object and asks it for
// the interface (the context is not used).
HRESULT __stdcall CreateMemStreamInstance(const IID * clsid, IUnknown * outer, DWORD context, const IID * riid, void * * ppv) {
	IClassFactory * factory;
	HRESULT hr = GetMemStreamClassObject(clsid, &IID_IClassFactory, (void * *)&factory);
	if (hr >= 0) {
		IUnknown * object;
		hr = factory->CreateInstance(outer, *riid, (void * *)&object);
		if (hr >= 0) {
			hr = object->QueryInterface(*riid, ppv);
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

// Address: 0x00174BC0
// Status: matching
// The entry point: makes a memory stream and gives it the buffer.
HRESULT __stdcall CreateMemStreamFromBuffer(void * buffer, DWORD length, IMemoryStream * * out, IUnknown * outer) {
	HRESULT hr = CreateMemStreamInstance(&CLSID_MemStream, outer, 1, &IID_IMemoryStream, (void * *)out);
	if (hr >= 0) {
		HRESULT result = ((CMemStream *)*out)->InitStream(buffer, length);
		if (result < 0) {
			if (*out != NULL) {
				(*out)->Release();
				*out = NULL;
			}
		}
		return result;
	}
	return hr;
}

// Address: 0x002651AC
LONG g_memStreamLockCount = 0;
