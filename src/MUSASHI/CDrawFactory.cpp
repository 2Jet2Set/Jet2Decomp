/* JSRF Decompilation: MUSASHI/CDrawFactory.cpp
The maker of the drawing objects, CDrawFactory (CDrawFactory.hpp). Its Create functions are with the class that they
make. In the file of each class the first function that deletes the class comes out last (docs/layout.md, "The front
end's list").
*/
#include "fold_CDrawFactory.h"
#include "DrawObjects.hpp"

// Address: 0x00156DF0
// Status: matching
HRESULT __stdcall CreateDrawFactory(CMGameGL * graphics, CDrawFactory * * out) {
	CDrawFactory * com = new CDrawFactory;
	if (com != NULL) {
		HRESULT res = com->QueryInterface(IID_CDrawFactory, (void * *)out);
		if (res >= 0) {
			res = com->Setup(graphics);
			if (res >= 0) {
				return 0;
			}
		}
		delete com;
		*out = NULL;
		return res;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x00156D60
// Status: matching
HRESULT __stdcall CDrawFactory::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CDrawFactory) || IsEqualIID(riid, IID_IUnknown)) {
		*ppvObject = this;
		this->AddRef();
		return S_OK;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x00156DC0
// Status: matching
ULONG __stdcall CDrawFactory::Release() {
	ULONG count = this->refCnt - 1;
	this->refCnt = count;
	if (count == 0) {
		this->Shutdown();
		delete this;
		count = 0;
	}
	return count;
}
