/* JSRF Decompilation: MUSASHI/RiffEntryPoints.cpp
CMRIFFFileFactory, 0x00172C70-0x00172FA0.
*/

#include "CStreamSound.hpp"

// The factory's constructor, defined where the factory is made (RiffFileFactory.cpp has why).
inline CMRIFFFileFactory::CMRIFFFileFactory() : reserved(0), refCnt(1) {
}

// Address: 0x00172D30
// Status: matching
// Constructs the object CMRIFFFile (0x118 bytes) for the outer object.
HRESULT __stdcall CreateRiffFile(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CMRIFFFile * object = new CMRIFFFile(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x00172DD0
// Status: matching
// Constructs the object CWave (0x28 bytes) for the outer object.
HRESULT __stdcall CreateWave(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CWave * object = new CWave(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x00172E70
// Status: matching
// IClassFactory::LockServer: counts the locks (g_riffLockCount).
HRESULT __stdcall CMRIFFFileFactory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_riffLockCount);
	} else {
		_InterlockedDecrement(&g_riffLockCount);
	}
	return S_OK;
}

// Address: 0x00172EA0
// Status: matching
// DllGetClassObject: the class factory of the library (a copy of GetInputManagerClassObject for this factory).
HRESULT __stdcall GetRiffClassObject(const IID * clsid, const IID * riid, void * * ppv) {
	if (SameIID(clsid, &CLSID_MRIFFFile)) {
		CMRIFFFileFactory * factory = new CMRIFFFileFactory;
		if (factory != NULL) {
			HRESULT hr = factory->QueryInterface(riid, ppv);
			factory->Release();
			return hr;
		}
		return E_OUTOFMEMORY;
	}
	return CLASS_E_CLASSNOTAVAILABLE;
}

// Address: 0x00172F20
// Status: matching
// CoCreateInstance for the library: gets the class factory, makes the object and asks it for
// the interface (the context is not used).
HRESULT __stdcall CreateRiffInstance(const IID * clsid, IUnknown * outer, DWORD context, const IID * riid, void * * ppv) {
	IClassFactory * factory;
	HRESULT hr = GetRiffClassObject(clsid, &IID_IClassFactory, (void * *)&factory);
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

// Address: 0x00172FA0
// Status: matching
// The entry point that makes an object of the library (a copy of CreateInputManager): the object
// is released again when its initialization fails.
extern "C" HRESULT __stdcall OpenWave(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags, IWaveStream * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateRiffInstance(&CLSID_MRIFFFile, outer, 1, &IID_CWave, (void * *)out);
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

extern LONG g_riffLockCount;

// Address: 0x002651A0
LONG g_riffLockCount = 0;
