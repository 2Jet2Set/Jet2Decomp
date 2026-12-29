// CompileFlags: /Ogityb2 /GF /GX /Gy
/* JSRF Decompilation: MUSASHI/InputManagerFactory.cpp
The object after Curves: the order the compiler emits Curves in ends there.
*/

#include "fold_InputManagerFactory.h"
#include "Curves.hpp"
#include "CEventGroup.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

// The device whose vertical blank callback setVBlankCallback sets
#include <xtl.h>

extern UINT g_vblankCount;

// Address: 0x0015FA60
// Status: matching
// The scalar deleting destructor, with this destructor expanded in it.
CMGameInput8Factory::~CMGameInput8Factory() {
}

// Address: 0x0015FA80
// Status: matching
// Slot 3 of the class factory (IClassFactory::CreateInstance): makes the manager for the
// interface ids it supports.
HRESULT __stdcall CMGameInput8Factory::CreateInstance(IUnknown * outer, const IID * riid, void * * ppv) {
	HRESULT hr;
	if (SameIID(riid, &IID_IUnknown) || SameIID(riid, &IID_IInputManager)) {
		hr = NewInputManager(outer, (CMGameInput8 * *)ppv);
	} else {
		*ppv = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// The names the factory's class goes by; no code reads them. Their strings lie ahead of the factory's vtable.
// Address: 0x0022EA10
const char * g_inputManagerProgIds[3] = { "MGameInput8", "MUSASHI.MGameInput8", "MUSASHI.MGameInput8.1" };
