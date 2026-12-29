/* JSRF Decompilation: MUSASHI/StreamFactory.cpp
0x00176150-0x0017669F: the class factory of the file streams (vtable 0x001E3F1C), the functions that make its four
classes and the entry points.

Order. The creators are static and stand ahead of the class, CreateInstance and LockServer are inline below it: in the
class body they would come out ahead of its scalar deleting destructor (docs/layout.md, "The front end's list").
*/

#include "fold_StreamFactory.h"
#include "CMFile2.hpp"
#include "CWindowedStream.hpp"
#include "LoopingStream.hpp"
#include "FileStream.hpp"
#include "CWave.hpp"

extern const IID CLSID_MFile2;

// The names the factory's class goes by; no code reads them.
// Address: 0x0022EBFC
const char * g_streamProgIds[3] = { "MFile2", "MUSASHI.MFile2", "MUSASHI.MFile2.1" };

// Address: 0x002651B8
LONG g_streamLockCount;

// Address: 0x00176280
// Status: matching
// Makes a buffered file for the outer object.
static HRESULT __stdcall CreateMFile2(IUnknown * outer, IUnknown * * out) {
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
// Makes a windowed stream for the outer object.
static HRESULT __stdcall CreateWindowedStream(IUnknown * outer, IUnknown * * out) {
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
// Makes a looping stream for the outer object.
static HRESULT __stdcall CreateLoopingStream(IUnknown * outer, IUnknown * * out) {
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
// Makes a file stream for the outer object.
static HRESULT __stdcall CreateFileStream(IUnknown * outer, IUnknown * * out) {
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

// The class factory of the file streams.
class CMFile2Factory : public IClassFactory {
public:
	CMFile2Factory() : outer(NULL), refCnt(1) {}

	// Address: 0x00176150
	// Status: matching
	virtual ~CMFile2Factory() {}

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

// Address: 0x00176170
// Status: matching
// IUnknown and IID_IBufferedFile give the buffered file, the ids of the three streams the stream.
inline HRESULT __stdcall CMFile2Factory::CreateInstance(IUnknown * outer, REFIID riid, void * * out) {
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IBufferedFile)) {
		return CreateMFile2(outer, (IUnknown * *)out);
	}
	if (IsSameIID(riid, IID_CWindowedStream)) {
		return CreateWindowedStream(outer, (IUnknown * *)out);
	}
	if (IsSameIID(riid, IID_CLoopingStream)) {
		return CreateLoopingStream(outer, (IUnknown * *)out);
	}
	if (IsSameIID(riid, IID_IFileStream)) {
		return CreateFileStream(outer, (IUnknown * *)out);
	}
	*out = NULL;
	return E_NOINTERFACE;
}

// Address: 0x00176500
// Status: matching
inline HRESULT __stdcall CMFile2Factory::LockServer(BOOL lock) {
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
HRESULT __stdcall GetStreamClassObject(REFCLSID clsid, REFIID riid, void * * out) {
	if (IsSameIID(clsid, CLSID_MFile2)) {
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
HRESULT __stdcall CreateStreamInstance(REFCLSID clsid, IUnknown * outer, DWORD context, REFIID riid, void * * out) {
	IClassFactory * factory;
	HRESULT hr = GetStreamClassObject(clsid, IID_IClassFactory, (void * *)&factory);
	if (hr >= 0) {
		IUnknown * object;
		hr = factory->CreateInstance(outer, riid, (void * *)&object);
		if (hr >= 0) {
			hr = object->QueryInterface(riid, out);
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
// The entry point that makes a file stream and opens it; the stream is released again when that fails.
extern "C" HRESULT __stdcall OpenStream(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags, IFileStream * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateStreamInstance(CLSID_MFile2, outer, 1, IID_IFileStream, (void * *)out);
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
