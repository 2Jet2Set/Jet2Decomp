/* JSRF Decompilation: MUSASHI/RiffFileFactory.cpp
The class factory of the RIFF files and the library's entry point for a wave.

CreateInstance and LockServer are inline below the class: in its body they would come out ahead of its scalar deleting
destructor (docs/layout.md, "The front end's list").
*/

#include "fold_RiffFileFactory.h"
#include "CStreamSound.hpp"

extern const IID CLSID_MRIFFFile;

// No code reads these.
// Address: 0x0022EBE4
const char * g_riffProgIds[3] = { "MRIFFFile", "MUSASHI.MRIFFFile", "MUSASHI.MRIFFFile.1" };

// Address: 0x002651A0
LONG g_riffLockCount = 0;

// Address: 0x00172D30
// Status: matching
static HRESULT __stdcall CreateRiffFile(IUnknown * outer, IUnknown * * out) {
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
static HRESULT __stdcall CreateWave(IUnknown * outer, IUnknown * * out) {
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

class CMRIFFFileFactory : public IClassFactory {
public:
	CMRIFFFileFactory() : outer(NULL), refCnt(1) {}

	// Address: 0x00172C70
	// Status: matching
	virtual ~CMRIFFFileFactory() {}

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) {
		HRESULT hr;
		if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IClassFactory)) {
			*ppvObject = this;
			AddRef();
			hr = S_OK;
		} else {
			if (outer != NULL) {
				hr = outer->QueryInterface(riid, ppvObject);
			} else {
				*ppvObject = NULL;
				hr = E_NOINTERFACE;
			}
		}
		return hr;
	}

	virtual ULONG __stdcall AddRef() {
		return _InterlockedIncrement((long *)&refCnt);
	}

	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}

	virtual HRESULT __stdcall CreateInstance(IUnknown * outer, REFIID riid, void * * out);
	virtual HRESULT __stdcall LockServer(BOOL lock);

private:
	IUnknown * outer;
	ULONG refCnt;
};

// Address: 0x00172C90
// Status: matching
inline HRESULT __stdcall CMRIFFFileFactory::CreateInstance(IUnknown * outer, REFIID riid, void * * out) {
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CMRIFFFile)) {
		return CreateRiffFile(outer, (IUnknown * *)out);
	}
	if (IsSameIID(riid, IID_CWave)) {
		return CreateWave(outer, (IUnknown * *)out);
	}
	*out = NULL;
	return E_NOINTERFACE;
}


// Address: 0x00172E70
// Status: matching
inline HRESULT __stdcall CMRIFFFileFactory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_riffLockCount);
	} else {
		_InterlockedDecrement(&g_riffLockCount);
	}
	return S_OK;
}

// Address: 0x00172EA0
// Status: matching
// The library's DllGetClassObject for the RIFF files.
HRESULT __stdcall GetRiffClassObject(REFCLSID clsid, REFIID riid, void * * ppv) {
	if (IsSameIID(clsid, CLSID_MRIFFFile)) {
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
// CoCreateInstance for the RIFF files; the context is not used.
HRESULT __stdcall CreateRiffInstance(REFCLSID clsid, IUnknown * outer, DWORD context, REFIID riid, void * * ppv) {
	IClassFactory * factory;
	HRESULT hr = GetRiffClassObject(clsid, IID_IClassFactory, (void * *)&factory);
	if (hr >= 0) {
		IUnknown * object;
		hr = factory->CreateInstance(outer, riid, (void * *)&object);
		if (hr >= 0) {
			hr = object->QueryInterface(riid, ppv);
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
// Makes a wave and opens it (IFileStream::Open).
extern "C" HRESULT __stdcall OpenWave(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags,
		IWaveStream * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateRiffInstance(CLSID_MRIFFFile, outer, CLSCTX_INPROC_SERVER, IID_CWave, (void * *)out);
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
