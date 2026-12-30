/* JSRF Decompilation: MUSASHI/CDirectInput8.cpp
DirectInput 8 on the Xbox, CDirectInput8 (CDirectInput8.hpp): its devices are the gamepads of the four ports.
*/

#include "fold_CDirectInput8.h"
#include "CDirectInput8.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

// Address: 0x001667D0
// Status: matching
ULONG __stdcall CDirectInput8::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		delete this;
		return 0;
	}
	return this->refCnt;
}

// Address: 0x00166800
// Status: matching
// Makes the gamepads, and starts XInput once.
HRESULT __stdcall CDirectInput8::Initialize(DWORD instance, DWORD version) {
	HRESULT hr;
	if (this->version != 0) {
		hr = CO_E_ALREADYINITIALIZED;
	} else if (version == DIRECTINPUT_VERSION) {
		if (!g_initDevicesDone) {
			XInitDevices(0, NULL);
			g_initDevicesDone = TRUE;
		}
		UINT n;
		for (n = 0; n < 4; n++) {
			this->gamepads[n] = new CGamepad(NULL);
			if (this->gamepads[n] != NULL) {
				hr = S_OK;
			} else {
				hr = E_OUTOFMEMORY;
			}
			if (hr < 0) {
				break;
			}
		}
		if (hr >= 0) {
			this->instance = instance;
			this->version = DIRECTINPUT_VERSION;
		} else {
			for (int i = 0; i < 4; i++) {
				if (this->gamepads[i] != NULL) {
					this->gamepads[i]->Release();
					this->gamepads[i] = NULL;
				}
			}
		}
	} else {
		hr = (DIRECTINPUT_VERSION < version) ? DIERR_OLDDIRECTINPUTVERSION : E_FAIL;
	}
	return hr;
}

// Address: 0x00166940
// Status: matching
// The id is the one that EnumDevices gave the gamepad.
HRESULT __stdcall CDirectInput8::CreateDevice(REFGUID rguid, IDirectInputDevice8 * * out, IUnknown * outer) {
	const GamepadId * id = (const GamepadId *)&rguid;
	if (this->version != 0) {
		if (out != NULL && id->manager == this && id->index != 0) {
			UINT port = id->index - 1;
			CGamepad * controller = this->gamepads[port];
			if (controller != NULL) {
				controller->AddRef();
				*out = this->gamepads[port];
				return S_OK;
			}
		}
		return E_INVALIDARG;
	}
	return DIERR_NOTINITIALIZED;
}

// Address: 0x001669A0
// Status: matching
// Every port has its gamepad, but DIEDFL_ATTACHEDONLY passes over the empty ones. A gamepad is opened when it wasn't yet,
// and one that is gone by then is passed over too.
HRESULT __stdcall CDirectInput8::EnumDevices(DWORD type, LPDIENUMDEVICESCALLBACK callback, void * ref, DWORD flags) {
	DIDEVICEINSTANCE instance;
	DWORD insertions;
	DWORD removals;
	if (this->version != 0) {
		if (callback != NULL) {
			if (!XGetDeviceChanges(&XDEVICE_TYPE_GAMEPAD_TABLE, &insertions, &removals)) {
				if (type != 0 && type != 4) {
					return S_OK;
				}
				DWORD devices = XGetDevices(&XDEVICE_TYPE_GAMEPAD_TABLE);
				HRESULT hr = S_OK;
				BOOL more = TRUE;
				for (UINT port = 0; port < 4; port++) {
					if ((flags & DIEDFL_ATTACHEDONLY) != 0 && (devices & (1 << port)) == 0) {
						continue;
					}
					memset(&instance, 0, sizeof(instance));
					instance.dwSize = sizeof(instance);
					hr = this->gamepads[port]->GetDeviceInfo(&instance);
					if (hr < 0) {
						GamepadId id;
						memset(&id, 0, sizeof(id));
						id.manager = this;
						id.index = (WORD)(port + 1);
						hr = this->gamepads[port]->Initialize(this->instance, this->version, *(const GUID *)&id);
						if (hr >= 0) {
							hr = this->gamepads[port]->GetDeviceInfo(&instance);
						}
					}
					if (hr >= 0) {
						more = callback(&instance, ref);
					} else if (hr == DIERR_NOTINITIALIZED || hr == HRESULT_FROM_WIN32(ERROR_DEVICE_NOT_CONNECTED)) {
						hr = 1;
					}
					if (hr < 0 || more == 0) {
						break;
					}
				}
				return hr;
			}
			return E_FAIL;
		}
		return E_INVALIDARG;
	}
	return DIERR_NOTINITIALIZED;
}

// Address: 0x00166B40
// Status: matching
HRESULT __stdcall CDirectInput8::EnumDevicesBySemantics(const char * userName, DIACTIONFORMAT * format, void * callback,
		void * ref, DWORD flags) {
	return E_NOTIMPL;
}

// Address: 0x00166C30
// Status: matching
CDirectInput8::CDirectInput8(IUnknown * outer)
 : outer(outer), refCnt(1), version(0), instance(0), unused_0x14(0) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	memset(this->gamepads, 0, sizeof(this->gamepads));
	_InterlockedIncrement((long *)&g_directInputCount);
}

// Address: 0x00166B50
// Status: matching
CDirectInput8::~CDirectInput8() {
	for (int i = 0; i < 4; i++) {
		if (this->gamepads[i] != NULL) {
			this->gamepads[i]->Release();
			this->gamepads[i] = NULL;
		}
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement((long *)&g_directInputCount);
}

// Address: 0x00166BA0
// Status: matching
HRESULT __stdcall CDirectInput8::QueryInterface(REFIID riid, void * * out) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IDirectInput8)) {
		*out = this;
		this->AddRef();
		hr = S_OK;
	} else if (this->outer != NULL) {
		hr = this->outer->QueryInterface(riid, out);
	} else {
		*out = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x00166C80
// Status: matching

// Address: 0x00265188
UINT g_directInputCount = 0;

// LockServer counts in g_directInputLockCount; nothing uses this one.
// Address: 0x0026518C
LONG g_directInputServerLocks = 0;

// Address: 0x00265190
BOOL g_initDevicesDone = 0;

// GUIDs of dinput.h, and the ids of the classes here
// Address: 0x001E20B8
extern const IID GUID_Spring = { 0x13541c27, 0x8e33, 0x11d0, { 0x9a, 0xd0, 0x0, 0xa0, 0xc9, 0xa0, 0x6e, 0x35 } };

// Address: 0x001E20C8
extern const IID GUID_SawtoothDown = { 0x13541c26, 0x8e33, 0x11d0, { 0x9a, 0xd0, 0x0, 0xa0, 0xc9, 0xa0, 0x6e, 0x35 } };

// Address: 0x001E20D8
extern const IID GUID_SawtoothUp = { 0x13541c25, 0x8e33, 0x11d0, { 0x9a, 0xd0, 0x0, 0xa0, 0xc9, 0xa0, 0x6e, 0x35 } };

// Address: 0x001E20E8
extern const IID GUID_Triangle = { 0x13541c24, 0x8e33, 0x11d0, { 0x9a, 0xd0, 0x0, 0xa0, 0xc9, 0xa0, 0x6e, 0x35 } };

// Address: 0x001E20F8
extern const IID GUID_RampForce = { 0x13541c21, 0x8e33, 0x11d0, { 0x9a, 0xd0, 0x0, 0xa0, 0xc9, 0xa0, 0x6e, 0x35 } };

// Address: 0x001E2108
extern const IID GUID_ConstantForce = { 0x13541c20, 0x8e33, 0x11d0, { 0x9a, 0xd0, 0x0, 0xa0, 0xc9, 0xa0, 0x6e, 0x35 } };

// Address: 0x001E2118
extern const IID GUID_Button = { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

// Address: 0x001E2128
extern const IID GUID_Slider = { 0xa36d02e4, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

// Address: 0x001E2138
extern const IID GUID_YAxis = { 0xa36d02e1, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

// Address: 0x001E2148
extern const IID GUID_XAxis = { 0xa36d02e0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

// Address: 0x001E2158
extern const IID IID_IDirectInputDevice8 = {
	0x54d41080, 0xdc15, 0x4833, { 0xa4, 0x1b, 0x74, 0x8f, 0x73, 0xa3, 0x81, 0x79 }
};

// Address: 0x001E2168
extern const IID IID_IDirectInput8 = { 0xbf798030, 0x483a, 0x4da2, { 0xaa, 0x99, 0x5d, 0x64, 0xed, 0x36, 0x97, 0x0 } };

// Address: 0x001E2178
extern const IID CLSID_DirectInput8 = { 0x25e609e4, 0xb259, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x0, 0x0 } };

// Where g_joystickDataFormat has the axes, the buttons and the pad in a DIJOYSTATE
// Address: 0x0022EAA8
DIOBJECTDATAFORMAT g_joystickObjectFormats[17] = {
	{ &GUID_XAxis, DIJOFS_X, DIDFT_AXIS | DIDFT_MAKEINSTANCE(0), 0 },
	{ &GUID_YAxis, DIJOFS_Y, DIDFT_AXIS | DIDFT_MAKEINSTANCE(1), 0 },
	{ &GUID_Slider, DIJOFS_SLIDER(0), DIDFT_AXIS | DIDFT_MAKEINSTANCE(2), 0 },
	{ &GUID_Slider, DIJOFS_SLIDER(1), DIDFT_AXIS | DIDFT_MAKEINSTANCE(3), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(0), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(0), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(1), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(1), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(2), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(2), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(3), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(3), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(4), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(4), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(5), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(5), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(6), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(6), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(7), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(7), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(8), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(8), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(9), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(9), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(10), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(10), 0 },
	{ &GUID_Button, DIJOFS_BUTTON(11), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(11), 0 },
	{ &GUID_Button, DIJOFS_POV(0), DIDFT_POV | DIDFT_MAKEINSTANCE(0), 0 }
};

// Address: 0x001E2188
const DIDATAFORMAT g_joystickDataFormat = {
	sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_ABSAXIS, sizeof(DIJOYSTATE), 17, g_joystickObjectFormats
};
