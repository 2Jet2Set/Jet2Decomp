/* JSRF Decompilation: MUSASHI/CMGameInput8.cpp
The manager of the input, CMGameInput8 (CMGameInput8.hpp).
*/

#include "fold_CMGameInput8.h"
#include "PlacementNew.h"
#include <xtl.h>
#include "CMGameInput8.hpp"
#include "ControllerItemTypes.hpp"
#include "Controller.hpp"

// Address: 0x001616F0
// Status: matching
CMGameInput8::CMGameInput8(IUnknown * owner)
	: owner(owner), refCnt(1), instance(0), window(0), enumInterval(1), framesSinceEnum(0), directInput(NULL), setup(NULL) {
	if (this->owner != NULL) {
		this->owner->AddRef();
	}
	_InterlockedIncrement(&g_inputObjectCount);
}

// Address: 0x0015FD40
// Status: matching
ULONG __stdcall CMGameInput8::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		if (this != NULL) {
			delete this;
		}
		return 0;
	}
	return this->refCnt;
}

// Address: 0x0015FD70
// Status: matching
// Makes the device of DirectInput and the one of the library around it.
HRESULT __stdcall CreateInputDevice(CMGameInput8 * con, REFGUID instance, CInputDevice * * device, IUnknown * outer) {
	HRESULT result;
	if (con->directInput) {
		IDirectInputDevice8 * lower;
		*device = NULL;
		HRESULT hr = con->directInput->CreateDevice(instance, &lower, outer);
		if (hr < 0) {
			result = hr;
		} else {
			CInputDevice * object = new CInputDevice(NULL);
			if (object == NULL) {
				hr = E_OUTOFMEMORY;
			} else {
				hr = object->Initialize((DWORD)con, con->window, lower);
				if (hr >= 0) {
					object->AddRef();
					*device = object;
				}
				object->Release();
			}
			result = hr;
			if (lower) {
				lower->Release();
			}
		}
	} else {
		result = CO_E_NOTINITIALIZED;
	}
	return result;
}

// Address: 0x0015FE60
// Status: matching
HRESULT __stdcall CMGameInput8::CreateController(void * entry, DWORD * out) {
	HRESULT hr;
	if (this->directInput != NULL) {
		if (entry != NULL && out != NULL) {
			*out = 0;
			CController * object = new CController(NULL);
			if (object == NULL) {
				hr = E_OUTOFMEMORY;
			} else {
				hr = object->Configure((IUnknown *)this, (ControllerInit *)entry);
				if (hr >= 0) {
					object->AddRef();
					*out = (DWORD)object;
				}
				object->Release();
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0015FF10
// Status: matching
HRESULT __stdcall CMGameInput8::Initialize(DWORD instance, DWORD window, DWORD unused) {
	if (this->directInput != NULL) {
		return CO_E_ALREADYINITIALIZED;
	}
	HRESULT hr = DirectInput8Create(instance, DIRECTINPUT_VERSION, IID_IDirectInput8, (void * *)&this->directInput, NULL);
	if (hr >= 0) {
		this->instance = instance;
		this->window = window;
	}
	return hr;
}

// Address: 0x0015FF60
// Status: matching
HRESULT __stdcall CMGameInput8::SetEnumInterval(UINT interval) {
	this->enumInterval = interval;
	this->framesSinceEnum = 0;
	return S_OK;
}

// Address: 0x0015FF80
// Status: matching
HRESULT __stdcall CMGameInput8::ShowControlPanel() {
	if (this->directInput != NULL) {
		return this->directInput->RunControlPanel(this->window, 0);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0015FFB0
// Status: matching
inline HRESULT __stdcall CMGameInput8::Shutdown() {
	this->RemoveController(NULL);
	this->RemoveDevice(NULL);
	this->setup = NULL;
	return S_OK;
}

// Address: 0x0015FFE0
// Status: matching
HRESULT __stdcall CMGameInput8::GetControllerStates(DWORD index, ControllerRequest * request) {
	CController * controller;
	HRESULT hr = this->GetController(index, &controller);
	if (hr >= 0) {
		hr = controller->GetControllerStates(request);
		if (controller != NULL) {
			controller->Release();
		}
	}
	return hr;
}

// Address: 0x00160020
// Status: matching
// Symbol: ?size@?$vector@UDIDEVICEINSTANCE@@V?$allocator@UDIDEVICEINSTANCE@@@std@@@std@@QBEIXZ

// Address: 0x00160050
// Status: matching
// Symbol: ?empty@?$vector@UDIDEVICEINSTANCE@@V?$allocator@UDIDEVICEINSTANCE@@@std@@@std@@QBE_NXZ

static inline bool SameIID(REFIID a, REFIID b);

// Address: 0x00160080
// Status: matching
HRESULT __stdcall CMGameInput8::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (SameIID(riid, IID_IUnknown) || SameIID(riid, IID_IInputManager)) {
		*ppvObject = this;
		this->AddRef();
		hr = S_OK;
	} else if (this->owner != NULL) {
		hr = this->owner->QueryInterface(riid, ppvObject);
	} else {
		*ppvObject = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x00160110
// Status: matching
// Symbol: ?fill@std@@YAXV?$_Ptrit@UDIDEVICEINSTANCE@@HPAU1@AAU1@PAU1@AAU1@@1@0ABUDIDEVICEINSTANCE@@@Z

// Address: 0x00160140
// Status: matching
// Symbol: ?_Copy_backward_opt@std@@YA?AV?$_Ptrit@UDIDEVICEINSTANCE@@HPAU1@AAU1@PAU1@AAU1@@1@V21@00U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x00160190
// Status: matching
// The first part of PollDevices. The iterator is stepped with ++device: the post-increment is ready a pass later and puts
// the function behind the next ones.
HRESULT __stdcall ReadDevices(CMGameInput8 * con, UINT * count) {
	HRESULT hr;
	if (con->directInput != NULL) {
		std::vector<DevicePtr>::iterator device = con->devices.begin();
		hr = S_OK;
		for (; device != con->devices.end(); ++device) {
			CInputDevice * object = *device;
			if (object != NULL) {
				hr = object->ReadDeviceState();
				if (hr < 0) {
					break;
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	if (count != NULL) {
		*count = con->devices.size();
	}
	return hr;
}

// Address: 0x00160200
// Status: matching
HRESULT __stdcall CMGameInput8::FindDeviceByName(char * name, BYTE index, IInputDevice * * out) {
	HRESULT hr = DIERR_OBJECTNOTFOUND;
	UINT n = 0;
	*out = NULL;
	for (std::vector<DevicePtr>::iterator device = this->devices.begin(); device != this->devices.end(); ++device) {
		CInputDevice * object = *device;
		if (object != NULL && lstrcmpA(name, object->info.instance.tszProductName) == 0) {
			if (n == index) {
				object->AddRef();
				*out = object;
				hr = S_OK;
				break;
			}
			n++;
		}
	}
	return hr;
}

// Address: 0x00160270
// Status: matching
HRESULT __stdcall CMGameInput8::FindDeviceByProductId(REFGUID guid, BYTE index, IInputDevice * * out) {
	HRESULT hr = DIERR_OBJECTNOTFOUND;
	*out = NULL;
	UINT n = 0;
	for (std::vector<DevicePtr>::iterator device = this->devices.begin(); device != this->devices.end(); ++device) {
		CInputDevice * object = *device;
		if (object != NULL && IsSameIID(guid, object->info.instance.guidProduct)) {
			if (n == index) {
				object->AddRef();
				*out = object;
				hr = S_OK;
				break;
			}
			n++;
		}
	}
	return hr;
}

// type is a DI8DEVTYPE_*, or a class of version 7: a mouse, a keyboard or any joystick.
#define IS_DEVICE_OF_TYPE(devType, type) \
	((type == DIDEVTYPE_MOUSE && GET_DIDEVICE_TYPE(devType) == DI8DEVTYPE_MOUSE) || \
	(type == DIDEVTYPE_KEYBOARD && GET_DIDEVICE_TYPE(devType) == DI8DEVTYPE_KEYBOARD) || \
	(type == DIDEVTYPE_JOYSTICK && GET_DIDEVICE_TYPE(devType) >= DI8DEVTYPE_JOYSTICK) || \
	GET_DIDEVICE_TYPE(devType) == type)

// Address: 0x00160310
// Status: matching
// type is as in IS_DEVICE_OF_TYPE; 0 takes every device.
HRESULT __stdcall CMGameInput8::FindDeviceByType(UINT type, BYTE index, IInputDevice * * out) {
	HRESULT hr = DIERR_OBJECTNOTFOUND;
	UINT n = 0;
	*out = NULL;
	for (std::vector<DevicePtr>::iterator device = this->devices.begin(); device != this->devices.end(); ++device) {
		CInputDevice * object = *device;
		if (object != NULL && (type == 0 || IS_DEVICE_OF_TYPE(object->info.caps.dwDevType, type))) {
			if (n == index) {
				object->AddRef();
				*out = object;
				hr = S_OK;
				break;
			}
			n++;
		}
	}
	return hr;
}

// Address: 0x001603B0
// Status: matching
// By name or by product (FIND_DEVICE_* in the second byte) or by type; the first byte counts the devices that fit.
// Without a key it is the index of the device.
HRESULT __stdcall CMGameInput8::FindDevice(void * key, UINT kindAndIndex, IInputDevice * * out) {
	if (this->directInput != NULL) {
		if (out != NULL) {
			UINT size = this->devices.size();
			UINT index = (BYTE)kindAndIndex;
			if (index < size) {
				if (key != NULL) {
					if ((BYTE)(kindAndIndex >> 8) == FIND_DEVICE_BY_NAME) {
						return FindDeviceByName((char *)key, index, out);
					}
					if ((BYTE)(kindAndIndex >> 8) == FIND_DEVICE_BY_PRODUCT) {
						return FindDeviceByProductId(*(const GUID *)key, index, out);
					}
					return FindDeviceByType((UINT)key, index, out);
				}
				CInputDevice * object = this->devices[index];
				if (object != NULL) {
					object->AddRef();
					*out = object;
					return S_OK;
				}
				*out = NULL;
				return DIERR_OBJECTNOTFOUND;
			}
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00160470
// Status: matching
HRESULT __stdcall CMGameInput8::GetController(UINT index, CController * * out) {
	if (this->directInput != NULL) {
		if (out != NULL && index < this->controllers.size()) {
			CController * object = this->controllers[index];
			if (object != NULL) {
				object->AddRef();
				*out = object;
				return S_OK;
			}
			*out = NULL;
			return DIERR_OBJECTNOTFOUND;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001604E0
// Status: matching
// The second part of PollDevices.
HRESULT __stdcall UpdateControllers(CMGameInput8 * con, UINT * count) {
	HRESULT hr;
	if (con->directInput != NULL) {
		std::vector<CController *>::iterator item = con->controllers.begin();
		hr = S_OK;
		for (; item != con->controllers.end(); ++item) {
			CController * object = *item;
			if (object != NULL) {
				hr = object->UpdateItems();
				if (hr < 0) {
					break;
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	if (count != NULL) {
		*count = con->controllers.size();
	}
	return hr;
}

// Address: 0x00160550
// Status: matching
// type as in FindDeviceByType.
HRESULT __stdcall CMGameInput8::CountDevicesOfType(UINT type, UINT * count) {
	if (this->directInput != NULL) {
		if (count != NULL) {
			if (type != 0) {
				UINT n = 0;
				std::vector<DevicePtr>::iterator device = this->devices.begin();
				std::vector<DevicePtr>::iterator last = this->devices.end();
				for (; device != last; ++device) {
					CInputDevice * object = *device;
					if (object != NULL && IS_DEVICE_OF_TYPE(object->info.caps.dwDevType, type)) {
						n++;
					}
				}
				*count = n;
			} else {
				*count = this->devices.size();
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00160610
// Status: matching
HRESULT __stdcall CMGameInput8::SetDevicesDoublePressTime(DWORD doublePressTime) {
	if (this->directInput != NULL) {
		for (std::vector<DevicePtr>::iterator device = this->devices.begin(); device != this->devices.end(); ++device) {
			CInputDevice * object = *device;
			if (object != NULL) {
				object->SetDoublePressTime(doublePressTime);
			}
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00160660
// Status: matching
// Symbol: ?copy_backward@std@@YA?AV?$_Ptrit@UDIDEVICEINSTANCE@@HPAU1@AAU1@PAU1@AAU1@@1@V21@00@Z

// Address: 0x001606A0
// Status: matching
// Symbol: ?_Uninit_copy@std@@YAPAUDIDEVICEINSTANCE@@V?$_Ptrit@UDIDEVICEINSTANCE@@HPAU1@AAU1@PAU1@AAU1@@1@0PAU2@AAV?$allocator@UDIDEVICEINSTANCE@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x001606E0
// Status: matching
// Symbol: ??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ

// Address: 0x00160710
// Status: matching
// Symbol: ?_Copy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEXII@Z

// Address: 0x00160830
// Status: matching
// Symbol: ?_Uninit_fill_n@std@@YAXPAUDIDEVICEINSTANCE@@IABU2@AAV?$allocator@UDIDEVICEINSTANCE@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x00160860
// Status: matching
// Symbol: ??1logic_error@std@@UAE@XZ

// Address: 0x001608A0
// Status: matching
// Symbol: ?what@logic_error@std@@UBEPBDXZ

// Address: 0x001608B0
// Status: matching
// Symbol: ?_Grow@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAE_NI_N@Z

// Address: 0x00160980
// Status: matching
// Symbol: ?_Ucopy@?$vector@UDIDEVICEINSTANCE@@V?$allocator@UDIDEVICEINSTANCE@@@std@@@std@@IAEPAUDIDEVICEINSTANCE@@V?$_Ptrit@UDIDEVICEINSTANCE@@HPAU1@AAU1@PAU1@AAU1@@2@0PAU3@@Z

// Address: 0x001609B0
// Status: matching
// Symbol: ?_Ufill@?$vector@UDIDEVICEINSTANCE@@V?$allocator@UDIDEVICEINSTANCE@@@std@@@std@@IAEPAUDIDEVICEINSTANCE@@PAU3@IABU3@@Z

// Address: 0x001609E0
// Status: matching
// Symbol: ?erase@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@II@Z

// Address: 0x00160AA0
// Status: matching
// Symbol: ?erase@?$vector@PAUCController@@V?$allocator@PAUCController@@@std@@@std@@QAE?AV?$_Ptrit@PAUCController@@HPAPAU1@AAPAU1@PAPAU1@AAPAU1@@2@V32@0@Z

// Address: 0x00160AE0
// Status: matching
// Symbol: ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z

// Address: 0x00160B90
// Status: matching
// Symbol: ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z

// Address: 0x00160C30
// Status: matching
CMGameInput8::~CMGameInput8() {
	this->Shutdown();
	if (this->directInput != NULL) {
		((IUnknown *)this->directInput)->Release();
		this->directInput = NULL;
	}
	if (this->owner != NULL) {
		this->owner->Release();
		this->owner = NULL;
	}
	_InterlockedDecrement(&g_inputObjectCount);
}

// Address: 0x00160CE0
// Status: matching
// Lets go of a device, NULL of all of them. The place of a single one stays, empty.
HRESULT __stdcall CMGameInput8::RemoveDevice(IUnknown * device) {
	HRESULT hr;
	if (device != NULL) {
		hr = DIERR_OBJECTNOTFOUND;
		std::vector<DevicePtr>::iterator it = this->devices.begin();
		std::vector<DevicePtr>::iterator last = this->devices.end();
		for (; it != last; it++) {
			if (*it == (CInputDevice *)device) {
				IUnknown * value = (IUnknown *)*it;
				if (value != NULL) {
					value->Release();
					*it = 0;
				}
				hr = S_OK;
				break;
			}
		}
	} else {
		for (std::vector<DevicePtr>::iterator it = this->devices.begin(); it != this->devices.end(); ++it) {
			IUnknown * value = (IUnknown *)*it;
			if (value != NULL) {
				value->Release();
				*it = 0;
			}
		}
		this->devices.clear();
		hr = S_OK;
	}
	return hr;
}

// Address: 0x00160D80
// Status: matching
// As RemoveDevice.
HRESULT __stdcall CMGameInput8::RemoveController(IUnknown * object) {
	HRESULT hr;
	if (object != NULL) {
		hr = DIERR_OBJECTNOTFOUND;
		std::vector<CController *>::iterator it = this->controllers.begin();
		std::vector<CController *>::iterator last = this->controllers.end();
		for (; it != last; it++) {
			if (*it == (CController *)object) {
				IUnknown * value = (IUnknown *)*it;
				if (value != NULL) {
					value->Release();
					*it = 0;
				}
				hr = S_OK;
				break;
			}
		}
	} else {
		for (std::vector<CController *>::iterator it = this->controllers.begin(); it != this->controllers.end(); ++it) {
			IUnknown * value = (IUnknown *)*it;
			if (value != NULL) {
				value->Release();
				*it = 0;
			}
		}
		this->controllers.clear();
		hr = S_OK;
	}
	return hr;
}

// Address: 0x00160E20
// Status: matching
// Symbol: ??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z

// Address: 0x00160E80
// Symbol: ??_Glength_error@std@@UAEPAXI@Z
// Status: matching

// Address: 0x00160EA0
// Status: matching

// Address: 0x00160EC0
// Status: matching
// Symbol: ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z

// Address: 0x00160F00
// Status: matching
// Symbol: ?_Xlen@?$vector@PAUCInputDevice@@V?$allocator@PAUCInputDevice@@@std@@@std@@IBEXXZ

// Address: 0x00160F80
// Status: matching
// Symbol: ??0logic_error@std@@QAE@ABV01@@Z

// Address: 0x00160FF0
// Status: matching
// Symbol: ??0length_error@std@@QAE@ABV01@@Z

// Address: 0x00161010
// Status: matching
// Symbol: ?_Insert_n@?$vector@PAUCInputDevice@@V?$allocator@PAUCInputDevice@@@std@@@std@@IAEXV?$_Ptrit@PAUCInputDevice@@HPAPAU1@AAPAU1@PAPAU1@AAPAU1@@2@IABQAUCInputDevice@@@Z

// Address: 0x001612B0
// Status: matching
// Symbol: ?_Insert_n@?$vector@UDIDEVICEINSTANCE@@V?$allocator@UDIDEVICEINSTANCE@@@std@@@std@@IAEXV?$_Ptrit@UDIDEVICEINSTANCE@@HPAU1@AAU1@PAU1@AAU1@@2@IABUDIDEVICEINSTANCE@@@Z

// Address: 0x001615F0
// Status: matching
// Symbol: ?resize@?$vector@PAUCController@@V?$allocator@PAUCController@@@std@@@std@@QAEXIPAUCController@@@Z

// Address: 0x00161670
// Status: matching
// Symbol: ?insert@?$vector@UDIDEVICEINSTANCE@@V?$allocator@UDIDEVICEINSTANCE@@@std@@@std@@QAE?AV?$_Ptrit@UDIDEVICEINSTANCE@@HPAU1@AAU1@PAU1@AAU1@@2@V32@ABUDIDEVICEINSTANCE@@@Z

inline ULONG __stdcall CMGameInput8::AddRef() {
	return _InterlockedIncrement((long *)&refCnt);
}

// Address: 0x001E1874
extern const IID g_rumbleProperty = { 0x5784b952, 0xf4bc, 0x11d1, { 0xa4, 0x96, 0x00, 0x00, 0xc0, 0x2d, 0xb0, 0xf3 } };

// Address: 0x001E1884
extern const IID IID_IControllerItem = { 0x588211e6, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E1894
const IID IID_CController = { 0x588211e5, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E18A4
extern const IID IID_CInputTracker = { 0x588211e4, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E18B4
const IID IID_IInputDevice = { 0x588211e3, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E18C4
const IID IID_IInputManager = { 0x588211e2, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E18D4
extern const IID IID_CDeviceObject = { 0x588211e1, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E18E4
const IID CLSID_MGameInput8 = { 0x588211e0, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x0026517C
LONG g_inputObjectCount = 0;

// LockServer counts in g_inputManagerLockCount; nothing uses this one.
// Address: 0x00265180
LONG g_inputServerLocks = 0;

// Address: 0x00161780
// Status: matching
// Symbol: ?push_back@?$vector@PAUCInputDevice@@V?$allocator@PAUCInputDevice@@@std@@@std@@QAEXABQAUCInputDevice@@@Z

// Address: 0x001617F0
// Status: matching
// Symbol: ?push_back@?$vector@UDIDEVICEINSTANCE@@V?$allocator@UDIDEVICEINSTANCE@@@std@@@std@@QAEXABUDIDEVICEINSTANCE@@@Z

// Address: 0x00161890
// Status: matching
HRESULT __stdcall CMGameInput8::AddController(CController * controller) {
	if (this->directInput != NULL) {
		if (controller != NULL) {
			controller->AddRef();
			this->controllers.push_back(controller);
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001618D0
// Status: matching
// The callback of EnumerateDevices: adds a copy to the list.
BOOL __stdcall AppendDeviceInstance(DIDEVICEINSTANCE * instance, std::vector<DIDEVICEINSTANCE> * list) {
	if (list != NULL) {
		DIDEVICEINSTANCE copy;
		if (instance != NULL) {
			copy = *instance;
		} else {
			memset(&copy, 0, sizeof copy);
		}
		list->push_back(copy);
	}
	return TRUE;
}

// Address: 0x00161920
// Status: matching
// Makes the devices when there are none (S_FALSE). Later it only looks whether as many are there: E_FAIL when not.
HRESULT __stdcall CMGameInput8::EnumerateDevices() {
	if (this->directInput != NULL) {
		std::vector<DIDEVICEINSTANCE> list;
		this->framesSinceEnum = 0;
		HRESULT hr = this->directInput->EnumDevices(0, (LPDIENUMDEVICESCALLBACK)AppendDeviceInstance, &list,
				DIEDFL_ATTACHEDONLY);
		if (hr >= 0) {
			if (this->devices.empty() && !list.empty()) {
				for (std::vector<DIDEVICEINSTANCE>::iterator instance = list.begin(); instance != list.end(); ++instance) {
					CInputDevice * device = NULL;
					if (!IsEqualGUID(instance->guidInstance, GUID_NULL)) {
						CreateInputDevice(this, instance->guidInstance, &device, NULL);
					}
					this->devices.push_back(device);
				}
				hr = S_FALSE;
			} else {
				hr = this->devices.size() == list.size() ? S_OK : E_FAIL;
			}
		}
		return hr;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00161A90
// Status: matching
// Looks for the devices again every enumInterval calls, and gets back those that were lost. The result of the loop is
// tested behind it: with `hr = result; break;` the registers are saved later.
HRESULT __stdcall CMGameInput8::RefreshDevices() {
	HRESULT hr;
	if (this->directInput != NULL) {
		hr = S_OK;
		if (this->enumInterval != 0) {
			this->framesSinceEnum++;
			if (this->framesSinceEnum >= this->enumInterval) {
				this->framesSinceEnum = 0;
				hr = EnumerateDevices();
			}
		}
		if (hr >= 0) {
			HRESULT result = S_OK;
			for (std::vector<DevicePtr>::iterator device = this->devices.begin(); device != this->devices.end(); ++device) {
				CInputDevice * object = *device;
				if (object != NULL) {
					result = object->ReacquireDevice();
				}
				if (result < 0) {
					break;
				}
			}
			if (result < 0) {
				hr = result;
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00161B00
// Status: matching
// Makes the controllers of the setup. The devices that none of them uses, as their reference counts tell, go.
HRESULT __stdcall CMGameInput8::CreateControllers(ControllerSetup * setup) {
	HRESULT hr;
	if (this->directInput != NULL) {
		if (this->controllers.size() != 0) {
			hr = CO_E_ALREADYINITIALIZED;
		} else if (setup != NULL && setup->size == sizeof(ControllerSetup)) {
			this->setup = setup;
			hr = S_OK;
			this->controllers.resize(setup->count);
			for (std::vector<DevicePtr>::iterator device = this->devices.begin(); device != this->devices.end(); ++device) {
				IUnknown * object = (IUnknown *)*device;
				if (object != NULL) {
					object->AddRef();
				}
			}
			for (UINT i = 0; i < setup->count; i++) {
				hr = this->CreateController(&setup->entries[i],(DWORD *)&this->controllers[i]);
				if (hr < 0) {
					break;
				}
			}
			if (hr >= 0) {
				for (std::vector<DevicePtr>::iterator device = this->devices.begin(); device != this->devices.end();
						++device) {
					IUnknown * object = (IUnknown *)*device;
					if (object != NULL && object->Release() == 1) {
						if (*device != NULL) {
							((IUnknown *)*device)->Release();
							*device = 0;
						}
					}
				}
			} else {
				this->Shutdown();
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00161C20
// Status: matching
// An original defect: before Initialize it says that it was called already.
HRESULT __stdcall CMGameInput8::PollDevices(UINT * deviceCount, UINT * controllerCount) {
	if (this->directInput != NULL) {
		HRESULT hr = ReadDevices(this, deviceCount);
		if (hr >= 0) {
			hr = UpdateControllers(this, controllerCount);
			if (hr >= 0) {
				hr = RefreshDevices();
			}
		}
		return hr;
	}
	return CO_E_ALREADYINITIALIZED;
}

// Layout: stand-in (QueryInterface waits a pass for the comparison of the ids, as in the objects under stdafx.h, whose
// IsSameIID is this; with the header the strings of this object are out of order. Symptom: with IsSameIID it comes out
// behind GetControllerStates (0x15FFE0), and the image has it behind the vector's size and empty (0x160020, 0x160050))
static inline bool SameIID(REFIID a, REFIID b) {
	return &a == &b ? true : !memcmp(&a, &b, sizeof(IID));
}
