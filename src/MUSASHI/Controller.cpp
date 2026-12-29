// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/Controller.cpp
The controllers of the input library, CController (CController.hpp).
*/

#include "stdafx.h"
#include "fold_Controller.h"
#include "Controller.hpp"
#pragma intrinsic(_InterlockedDecrement)

// Address: 0x00163B90
// Status: matching
// Quality: stand-in (the last reference calls a scalar deleting destructor written out by hand where delete this is plainly meant)
ULONG __stdcall CController::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		if (this != NULL) {
			this->Destroy(1);
		}
		return 0;
	}
	return this->refCnt;
}

// Address: 0x00163BC0
// Status: matching
// Makes an item for one of the controllers.
HRESULT __stdcall CController::CreateItem(ControllerItemDescription * entry, IUnknown ** out) {
	if (this->manager != 0) {
		if (out != NULL && entry != NULL && (UINT)entry->controller < (UINT)this->controllerCount) {
			CControllerItem * item = new CControllerItem(NULL);
			if (item == NULL) return E_OUTOFMEMORY;
			HRESULT hr = item->SetDescription(entry);
			if (hr >= 0) { item->AddRef(); *out = (IUnknown *)item; }
			item->Release();
			return hr;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00163CD0
// Status: matching
// Makes and adds an item for each entry, up to the first that fails; done is how many went through.
HRESULT __stdcall CController::CreateItems(UINT count, ControllerItemDescription * entries, UINT * done) {
	HRESULT hr;
	UINT n;
	if (this->manager != 0) {
		if (count != 0 && entries != NULL) {
			IUnknown * device;
			n = 0;
			for (; n < count; n++) {
				hr = this->CreateItem(&entries[n], &device);
				if (hr < 0) {
					break;
				}
				hr = this->AddItem((CControllerItem *)device);
				if (device != NULL) {
					device->Release();
					device = NULL;
				}
				if (hr < 0) {
					break;
				}
			}
			if (done != NULL) {
				*done = n;
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00163D80
// Status: matching
// Symbol: ?size@?$vector@UControllerRecord@@V?$allocator@UControllerRecord@@@std@@@std@@QBEIXZ

// Address: 0x00163DB0
// Status: matching
HRESULT __stdcall CController::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CController)) {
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

// Address: 0x00163E40
// Status: matching
// Symbol: ?fill@std@@YAXV?$_Ptrit@UControllerRecord@@HPAU1@AAU1@PAU1@AAU1@@1@0ABUControllerRecord@@@Z

// Address: 0x00163E70
// Status: matching
// Symbol: ?_Copy_backward_opt@std@@YA?AV?$_Ptrit@UControllerRecord@@HPAU1@AAU1@PAU1@AAU1@@1@V21@00U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x00163EB0
// Status: matching
// The index-th device of that product name.
HRESULT __stdcall CController::FindDeviceByName(char * name, BYTE index, CInputDevice * * out) {
	HRESULT hr = DIERR_OBJECTNOTFOUND;
	UINT count = 0;
	*out = NULL;
	for (DeviceVector::iterator it = this->devices.begin(); it != this->devices.end(); ++it) {
		CInputDevice * device = *it;
		if (device != NULL && lstrcmpA(name, device->info.instance.tszProductName) == 0) {
			if (count == index) {
				device->AddRef();
				*out = device;
				hr = S_OK;
				break;
			}
			count++;
		}
	}
	return hr;
}

// Address: 0x00163F30
// Status: matching
// The index-th device of that product.
HRESULT __stdcall CController::FindDeviceByProductId(REFGUID guid, BYTE index, CInputDevice * * out) {
	HRESULT hr = DIERR_OBJECTNOTFOUND;
	*out = NULL;
	UINT count = 0;
	for (DeviceVector::iterator it = this->devices.begin(); it != this->devices.end(); ++it) {
		CInputDevice * device = *it;
		if (device != NULL && IsSameIID(guid, device->info.instance.guidProduct)) {
			if (count == index) {
				device->AddRef();
				*out = device;
				hr = S_OK;
				break;
			}
			count++;
		}
	}
	return hr;
}

// Address: 0x00163FD0
// Status: matching
// The index-th device of a type: 0 any, DIDEVTYPE_MOUSE, _KEYBOARD and _JOYSTICK (every device but these two), else the
// exact type.
HRESULT __stdcall CController::FindDeviceByType(UINT type, BYTE index, CInputDevice * * out) {
	HRESULT hr = DIERR_OBJECTNOTFOUND;
	UINT count = 0;
	*out = NULL;
	for (DeviceVector::iterator it = this->devices.begin(); it != this->devices.end(); ++it) {
		CInputDevice * device = *it;
		if (device != NULL) {
			if (type != 0) {
				if (type == DIDEVTYPE_MOUSE) {
					if (GET_DIDEVICE_TYPE(device->info.caps.dwDevType) == DI8DEVTYPE_MOUSE) goto matched;
				} else if (type == DIDEVTYPE_KEYBOARD) {
					if (GET_DIDEVICE_TYPE(device->info.caps.dwDevType) == DI8DEVTYPE_KEYBOARD) goto matched;
				} else if (type == DIDEVTYPE_JOYSTICK) {
					if (GET_DIDEVICE_TYPE(device->info.caps.dwDevType) >= DI8DEVTYPE_JOYSTICK) goto matched;
				}
				if (GET_DIDEVICE_TYPE(device->info.caps.dwDevType) != type) continue;
			}
matched:
			if (count == index) {
				device->AddRef();
				*out = device;
				hr = S_OK;
				break;
			}
			count++;
		}
	}
	return hr;
}

// Address: 0x00164080
// Status: matching
// The device at an index (key 0), or the index-th device that matches the key. The low byte of kindAndIndex is the index,
// the next one what the key is.
HRESULT __stdcall CController::GetDevice(DWORD key, UINT kindAndIndex, CInputDevice * * out) {
	if (this->manager != 0) {
		if (out != NULL) {
			UINT size = this->devices.size();
			UINT index = LOBYTE(kindAndIndex);
			if (index < size) {
				if (key != 0) {
					if (HIBYTE(kindAndIndex) == FIND_DEVICE_BY_NAME) {
						return FindDeviceByName((char *)key, index, out);
					}
					if (HIBYTE(kindAndIndex) == FIND_DEVICE_BY_PRODUCT) {
						return FindDeviceByProductId(*(const GUID *)key, index, out);
					}
					return FindDeviceByType(key, index, out);
				}
				CInputDevice * device = this->devices[index];
				if (device != NULL) {
					device->AddRef();
					*out = device;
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

// Address: 0x00164150
// Status: matching
// Symbol: ?begin@?$list@PAUCControllerItem@@V?$allocator@PAUCControllerItem@@@std@@@std@@QAE?AViterator@12@XZ

// Address: 0x00164170
// Status: matching
// Symbol: ?copy_backward@std@@YA?AV?$_Ptrit@UControllerRecord@@HPAU1@AAU1@PAU1@AAU1@@1@V21@00@Z

// Address: 0x001641B0
// Status: matching
// Symbol: ?_Uninit_copy@std@@YAPAUControllerRecord@@V?$_Ptrit@UControllerRecord@@HPAU1@AAU1@PAU1@AAU1@@1@0PAU2@AAV?$allocator@UControllerRecord@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x001641E0
// Status: matching
// The index-th item of a controller, -1 of all of them.
HRESULT __stdcall CController::GetItem(int controller, UINT index, CControllerItem * * out) {
	HRESULT hr;
	if (this->manager != 0) {
		if (controller < this->controllerCount && index < this->items.size() && out != NULL) {
			if (controller >= 0) {
				UINT n = 0;
				hr = DIERR_OBJECTNOTFOUND;
				ItemListIt it = this->items.begin();
				for (; it != this->items.end(); ++it) {
					CControllerItem * item = *it;
					if (item != NULL && item->description.controller == controller) {
						if (n == index) {
							item->AddRef();
							*out = item;
							hr = S_OK;
							break;
						}
						n++;
					}
				}
			} else {
				ItemListIt it = this->items.begin();
				int n = index + 1;
				while (n > 0) {
					++it;
					n--;
				}
				(*it)->AddRef();
				*out = *it;
				hr = S_OK;
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x001642D0
// Status: matching
// Offers every device to each item, and NULL when it has seen them all.
HRESULT __stdcall CController::UpdateItems() {
	if (this->manager != 0) {
		for (ItemListIt it = this->items.begin(); it != this->items.end(); ++it) {
			CControllerItem * item = *it;
			if (item != NULL) {
				for (DeviceVector::iterator it = this->devices.begin(); it != this->devices.end(); ++it) {
					if (*it != NULL) item->UpdateState(*it);
				}
				item->UpdateState(NULL);
			}
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00164350
// Status: matching
// The state of a controller: that of its item with the largest value (CONTROLLER_REQUEST_LARGEST), else that of the first
// one that is not at rest.
HRESULT __stdcall CController::GetControllerState(int controller, ControllerRecord * out, DWORD flags) {
	if (this->manager != 0) {
		if (controller < 0 || controller >= this->controllerCount || out == NULL) return E_INVALIDARG;
		memset(out, 0, sizeof(*out));
		if (flags & CONTROLLER_REQUEST_LARGEST) {
			ItemListIt it = this->items.begin();
			for (; it != this->items.end(); ++it) {
				CControllerItem * item = *it;
				if (item != NULL && item->description.controller == controller && abs(item->value) > abs(out->value)) {
					out->value = item->value;
					out->held = item->held;
					out->signal = item->signal;
					out->doublePress = item->doublePress;
					out->userData = item->description.userData;
					out->userValue = item->description.userValue;
				}
			}
		} else {
			ItemListIt it = this->items.begin();
			for (; it != this->items.end(); ++it) {
				CControllerItem * item = *it;
				if (item != NULL && item->description.controller == controller) {
					out->value = item->value;
					out->held = item->held;
					out->signal = item->signal;
					out->doublePress = item->doublePress;
					out->userData = item->description.userData;
					out->userValue = item->description.userValue;
					if (out->value || out->held || out->signal || out->doublePress) break;
				}
			}
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001644C0
// Status: matching
// Sets the dead zone and the repeat times of all items of a controller.
HRESULT __stdcall CController::SetControllerParameters(int controller, const ControllerItemParameters * param) {
	if (this->manager != 0) {
		if (param != NULL) {
			for (ItemListIt it = this->items.begin(); it != this->items.end(); ++it) {
				CControllerItem * item = *it;
				if (item != NULL && item->description.controller == controller) item->SetParameters(param);
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00164530
// Status: matching
// The dead zone and the repeat times of the first item of a controller.
HRESULT __stdcall CController::GetControllerParameters(int controller, ControllerItemParameters * param) {
	HRESULT hr;
	if (this->manager != 0) {
		if (param != NULL) {
			hr = DIERR_OBJECTNOTFOUND;
			for (ItemListIt it = this->items.begin(); it != this->items.end(); ++it) {
				CControllerItem * item = *it;
				if (item != NULL && item->description.controller == controller) { hr = item->GetParameters(param); break; }
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x001645B0
// Status: matching
// Gets the state of every controller and, for each field asked for, the controllers where it is not 0.
HRESULT __stdcall CController::GetControllerStates(ControllerRequest * request) {
	HRESULT hr;
	ControllerRecord * records;
	UINT i = 0;
	if (this->manager != 0) {
		if (request == NULL || request->size != sizeof(ControllerRequest)) {
			hr = E_INVALIDARG;
		} else {
			records = &*this->records.begin();
			request->masks[0] = 0; request->masks[1] = 0; request->masks[2] = 0; request->masks[3] = 0; request->records = NULL;
			ControllerRecord * record = records;
			for (; i < (UINT)this->controllerCount; i++, record++) {
				GetControllerState(i, record, request->flags);
				if ((request->flags & CONTROLLER_REQUEST_VALUE) && record->value) request->masks[0] |= 1 << i;
				if ((request->flags & CONTROLLER_REQUEST_HELD) && record->held) request->masks[1] |= 1 << i;
				if ((request->flags & CONTROLLER_REQUEST_SIGNAL) && record->signal) request->masks[2] |= 1 << i;
				if ((request->flags & CONTROLLER_REQUEST_DOUBLE_PRESS) && record->doublePress) request->masks[3] |= 1 << i;
			}
			if (request->flags & CONTROLLER_REQUEST_RECORDS) request->records = records;
			hr = S_OK;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x001646C0
// Status: matching
// Without an item in the list the result is never set.
HRESULT __stdcall CController::GetItemDescriptions(UINT count, ControllerItemDescription * entries, UINT * done) {
	HRESULT hr;
	if (this->manager != 0) {
		if (count != 0 && entries != NULL) {
			UINT n = 0;
			for (ItemListIt it = this->items.begin(); it != this->items.end(); ++it) {
				CControllerItem * item = *it;
				if (item != NULL) {
					hr = item->GetDescription(&entries[n]);
					if (hr < 0) break;
					n++;
					if (n >= count) break;
				}
			}
			if (done != NULL) *done = n;
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00164750
// Status: matching
// Symbol: ?_Uninit_fill_n@std@@YAXPAUControllerRecord@@IABU2@AAV?$allocator@UControllerRecord@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x00164780
// Status: matching
// Symbol: ?_Ucopy@?$vector@UControllerRecord@@V?$allocator@UControllerRecord@@@std@@@std@@IAEPAUControllerRecord@@V?$_Ptrit@UControllerRecord@@HPAU1@AAU1@PAU1@AAU1@@2@0PAU3@@Z

// Address: 0x001647B0
// Status: matching
// Lets go of an item, NULL of all of them. Its place stays, empty.
HRESULT __stdcall CController::RemoveItem(CControllerItem * item) {
	HRESULT hr;
	if (item != NULL) {
		hr = DIERR_OBJECTNOTFOUND;
		ItemListIt it = this->items.begin();
		ItemListIt last = this->items.end();
		for (; it != last; ++it) {
			if (*it == item) {
				CControllerItem * value = *it;
				if (value != NULL) { value->Release(); *it = NULL; }
				hr = S_OK;
				break;
			}
		}
	} else {
		for (ItemListIt it = this->items.begin(); it != this->items.end(); ++it) {
			CControllerItem * value = *it;
			if (value != NULL) { value->Release(); *it = NULL; }
		}
		this->items.clear();
		hr = S_OK;
	}
	return hr;
}

// Address: 0x00164880
// Status: matching
// Symbol: ?erase@?$vector@UControllerRecord@@V?$allocator@UControllerRecord@@@std@@@std@@QAE?AV?$_Ptrit@UControllerRecord@@HPAU1@AAU1@PAU1@AAU1@@2@V32@0@Z

// Address: 0x001648D0
// Status: matching
// Symbol: ?_Ufill@?$vector@UControllerRecord@@V?$allocator@UControllerRecord@@@std@@@std@@IAEPAUControllerRecord@@PAU3@IABU3@@Z

// Address: 0x00164900
// Status: matching
// Lets go of a device, NULL of all of them. Its place stays, empty.
HRESULT __stdcall CController::RemoveDevice(CInputDevice * device) {
	HRESULT hr;
	if (device != NULL) {
		hr = DIERR_OBJECTNOTFOUND;
		DeviceVector::iterator it = this->devices.begin();
		DeviceVector::iterator last = this->devices.end();
		for (; it != last; it++) {
			if (*it == device) {
				CInputDevice * value = *it;
				if (value != NULL) { value->Release(); *it = NULL; }
				hr = S_OK;
				break;
			}
		}
	} else {
		for (DeviceVector::iterator it = this->devices.begin(); it != this->devices.end(); ++it) {
			CInputDevice * value = *it;
			if (value != NULL) { value->Release(); *it = NULL; }
		}
		this->devices.clear();
		hr = S_OK;
	}
	return hr;
}

// Address: 0x001649C0
// Status: matching
// Destroys records twice, the second time as a member.
CController::~CController() {
	RemoveItem(NULL);
	RemoveDevice(NULL);
	this->records.~vector();
	if (this->owner != NULL) { this->owner->Release(); this->owner = NULL; }
	_InterlockedDecrement(&g_inputObjectCount);
}

// Address: 0x00164AD0
// Status: matching
// Symbol: ?_Incsize@?$list@PAUCControllerItem@@V?$allocator@PAUCControllerItem@@@std@@@std@@IAEXI@Z

// Address: 0x00164B80
// Status: matching
// Symbol: ?_Xlen@?$vector@UControllerRecord@@V?$allocator@UControllerRecord@@@std@@@std@@IBEXXZ

// Address: 0x00164C00
// Status: matching
// Quality: stand-in (the scalar deleting destructor written out by hand as a virtual member; the class plainly has a virtual destructor)
CController * CController::Destroy(BYTE flags) {
	this->~CController();
	if (flags & 1) operator delete(this);
	return this;
}

// Address: 0x00164C20
// Status: matching
// Symbol: ?_Insert_n@?$vector@UControllerRecord@@V?$allocator@UControllerRecord@@@std@@@std@@IAEXV?$_Ptrit@UControllerRecord@@HPAU1@AAU1@PAU1@AAU1@@2@IABUControllerRecord@@@Z

// Address: 0x00164F20
// Status: matching
// Symbol: ?resize@?$vector@UControllerRecord@@V?$allocator@UControllerRecord@@@std@@@std@@QAEXIUControllerRecord@@@Z

// Address: 0x00164FD0
// Status: matching
CController::CController(IUnknown * owner)
	: owner(owner), refCnt(1), manager(0), controllerCount(0) {
	if (this->owner != NULL) this->owner->AddRef();
	memset(this->name, 0, sizeof(this->name));
	_InterlockedIncrement(&g_inputObjectCount);
}

// Address: 0x00165090
// Status: matching
HRESULT __stdcall CController::AddItem(CControllerItem * item) {
	if (this->manager != 0) {
		if (item != NULL) {
			item->AddRef();
			this->items.push_back(item);
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00165100
// Status: matching
// Symbol: ?resize@?$vector@UControllerRecord@@V?$allocator@UControllerRecord@@@std@@@std@@QAEXI@Z

// Address: 0x00165130
// Status: matching
// Finds the device of each group and makes the group's items. A group is left out when its device is missing or an
// earlier group has it; any other failure undoes everything.
HRESULT __stdcall CController::Configure(IUnknown * source, ControllerInit * init) {
	HRESULT hr;
	if (this->manager != 0) {
		hr = CO_E_ALREADYINITIALIZED;
	} else {
		if (source != NULL && init != NULL && init->dwSize == sizeof(ControllerInit)) {
			this->manager = (DWORD)source;
			this->controllerCount = init->controllers;
			lstrcpyA((char *)this->name, init->name);
			this->records.resize(init->controllers);
			hr = S_FALSE;
			for (UINT group = 0; group < init->groupCount; group++) {
				CInputDevice * device;
				ControllerGroup * g = &init->groups[group];
				hr = ((CMGameInput8 *)source)->FindDevice((void *)g->key, g->kindAndIndex, (IInputDevice * *)&device);
				if (hr >= 0) {
					hr = this->AddDevice(device);
					if (device != NULL) {
						device->Release();
						device = NULL;
					}
					if (hr == 0) {
						for (UINT n = 0; n < g->itemCount; n++) {
							IUnknown * item;
							hr = this->CreateItem(g->items + n, &item);
							if (hr < 0) {
								break;
							}
							hr = this->AddItem((CControllerItem *)item);
							if (item != NULL) {
								item->Release();
								item = NULL;
							}
							if (hr < 0) {
								break;
							}
						}
					}
					if (hr < 0) {
						break;
					}
				} else {
					hr = S_FALSE;
				}
			}
			if (hr < 0) {
				this->RemoveItem(NULL);
				this->RemoveDevice(NULL);
				this->manager = 0;
			}
		} else {
			hr = E_INVALIDARG;
		}
	}
	return hr;
}

