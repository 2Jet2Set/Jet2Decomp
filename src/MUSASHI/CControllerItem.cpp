// CompileFlags: /Ogityb2 /GF /GX /Gy
/* JSRF Decompilation: MUSASHI/CControllerItem.cpp
The inputs of a controller of the input library, CControllerItem (CControllerItem.hpp).
*/

#include "fold_CControllerItem.h"
#include "CControllerItem.hpp"

// Address: 0x00165E90
// Status: matching
ULONG __stdcall CControllerItem::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		delete this;
		return 0;
	}
	return this->refCnt;
}

// Address: 0x00165EC0
// Status: matching
// What the item is made from. Its objects end at the first 0.
HRESULT __stdcall CControllerItem::SetDescription(const ControllerItemDescription * description) {
	if (this->description.dwSize == sizeof(ControllerItemDescription)) {
		return CO_E_ALREADYINITIALIZED;
	}
	if (description != NULL && description->dwSize == sizeof(ControllerItemDescription)) {
		UINT n = 0;
		while (n < 8 && description->objects[n] != 0) {
			n++;
		}
		this->count = n;
		this->description = *description;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x00165F20
// Status: matching
HRESULT __stdcall CControllerItem::SetParameters(const ControllerItemParameters * parameters) {
	if (this->description.dwSize == sizeof(ControllerItemDescription)) {
		if (parameters != NULL && parameters->dwSize == sizeof(*parameters)) {
			if (parameters->dwFlags & ITEM_PARAMETER_DEAD_ZONE) {
				this->description.deadZone = parameters->deadZone;
				this->description.limit = parameters->limit;
			}
			if (parameters->dwFlags & ITEM_PARAMETER_REPEAT) {
				this->description.repeatDelay = parameters->repeatDelay;
				this->description.repeatInterval = parameters->repeatInterval;
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00165F70
// Status: matching
HRESULT __stdcall CControllerItem::GetParameters(ControllerItemParameters * parameters) {
	if (this->description.dwSize == sizeof(ControllerItemDescription)) {
		if (parameters != NULL && parameters->dwSize == sizeof(*parameters)) {
			DWORD flags = parameters->dwFlags;
			if (flags & ITEM_PARAMETER_DEAD_ZONE) {
				parameters->deadZone = this->description.deadZone;
				parameters->limit = this->description.limit;
			}
			if (flags & ITEM_PARAMETER_REPEAT) {
				parameters->repeatDelay = this->description.repeatDelay;
				parameters->repeatInterval = this->description.repeatInterval;
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00165FD0
// Status: matching
HRESULT __stdcall CControllerItem::GetState(ControllerItemState * state) {
	if (this->description.dwSize == sizeof(ControllerItemDescription)) {
		if (state != NULL) {
			state->value = this->value;
			state->held = this->held;
			state->signal = this->signal;
			state->doublePress = this->doublePress;
			state->userData = this->description.userData;
			state->userValue = this->description.userValue;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00166020
// Status: matching
HRESULT __stdcall CControllerItem::GetDescription(ControllerItemDescription * description) {
	if (this->description.dwSize == sizeof(ControllerItemDescription)) {
		if (description != NULL && description->dwSize == sizeof(ControllerItemDescription)) {
			*description = this->description;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00166060
// Status: matching
// With a device: notes which of the item's objects the device reports, and what the first one gives. Without one, at the
// end of an update: scales that to -10000..10000 between the dead zone and the limit, 0 unless every object has been
// reported, and counts the frames and gives the signal from it.
HRESULT __stdcall CControllerItem::UpdateState(CInputDevice * device) {
	if (this->description.dwSize == sizeof(ControllerItemDescription)) {
		if (device != NULL) {
			for (UINT n = 0; n < this->count; n++) {
				DWORD value;
				DWORD range;
				HRESULT hr = device->GetObjectValue(this->description.objects[n], &value, &range);
				if (hr >= 0 && value != 0) {
					if (n == 0) {
						this->raw = value;
						this->rawLimit = range;
					}
					this->reported |= 1 << n;
				}
			}
			return S_OK;
		}
		int scaled;
		if (~(-1 << this->count) == this->reported) {
			int raw = this->raw;
			int range = this->rawLimit;
			if (raw == 0) {
				scaled = 0;
			} else if (raw >= range) {
				scaled = 10000;
			} else if (raw <= -range) {
				scaled = -10000;
			} else {
				scaled = raw * 10000 / range;
			}
		} else {
			scaled = 0;
		}
		if (scaled >= 0) {
			if (scaled <= this->description.deadZone) {
				this->value = 0;
			} else if (scaled >= this->description.limit) {
				this->value = 10000;
			} else {
				this->value = (scaled - this->description.deadZone) * 10000 / (this->description.limit - this->description.deadZone);
			}
		} else {
			int magnitude = abs(scaled);
			if (magnitude <= this->description.deadZone) {
				this->value = 0;
			} else if (magnitude >= this->description.limit) {
				this->value = -10000;
			} else {
				this->value = (this->description.deadZone - magnitude) * 10000 / (this->description.limit - this->description.deadZone);
			}
		}
		int held = this->held;
		if (this->value != 0) {
			if (held >= 0) {
				this->held = held + 1;
			} else {
				this->held = 1;
			}
		} else if (held > 0) {
			this->held = -held;
		} else {
			this->held = 0;
		}
		held = this->held;
		int doublePress = this->doublePress;
		if (held == 1) {
			if (doublePress != 0) {
				this->doublePress = -doublePress;
			} else {
				this->doublePress = 1;
			}
		} else if (doublePress > 0) {
			doublePress++;
			this->doublePress = doublePress;
			if (doublePress > this->doublePressTime) {
				this->doublePress = 0;
			}
		} else {
			this->doublePress = 0;
		}
		held = this->held;
		if (held != 0) {
			if (held < 0) {
				this->reported = 0;
				this->signal = -1;
				return S_OK;
			}
			if (held == 1) {
				this->signal = 1;
				this->reported = 0;
				return S_OK;
			}
			int first = this->description.repeatDelay;
			if (held < first) {
				this->signal = 0;
				this->reported = 0;
				return S_OK;
			}
			if (held == first) {
				this->signal = 1;
				this->reported = 0;
				return S_OK;
			}
			BOOL noRepeat = this->description.repeatInterval == 0 || (held - first) % (int)this->description.repeatInterval != 0;
			if (noRepeat) {
				this->signal = 0;
				this->reported = 0;
				return S_OK;
			}
			this->signal = 1;
			this->reported = 0;
			return S_OK;
		}
		this->signal = 0;
		this->reported = 0;
		return S_OK;
	} else {
		return CO_E_NOTINITIALIZED;
	}
}

// Address: 0x00166240
// Status: matching
// The frames in which a second press is a double press; 0 is the default.
HRESULT __stdcall CControllerItem::SetDoublePressTime(DWORD doublePressTime) {
	if (this->description.dwSize == sizeof(ControllerItemDescription)) {
		if (doublePressTime == 0) {
			doublePressTime = DEFAULT_DOUBLE_PRESS_TIME;
		}
		this->doublePressTime = doublePressTime;
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00166270
// Status: matching
HRESULT __stdcall CControllerItem::GetDoublePressTime(DWORD * doublePressTime) {
	if (this->description.dwSize == sizeof(ControllerItemDescription)) {
		if (doublePressTime != NULL) {
			*doublePressTime = this->doublePressTime;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001662A0
// Status: matching
HRESULT __stdcall CControllerItem::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IControllerItem)) {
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

// Address: 0x00166330
// Status: matching
CControllerItem::CControllerItem(IUnknown * owner)
 : owner(owner), refCnt(1), value(0), held(0), doublePress(0), doublePressTime(DEFAULT_DOUBLE_PRESS_TIME), signal(0), raw(0), rawLimit(0), reported(0) {
	if (owner != NULL) {
		owner->AddRef();
	}
	memset(&this->description, 0, sizeof(this->description));
	_InterlockedIncrement(&g_inputObjectCount);
}

// Address: 0x001663A0
// Status: matching
CControllerItem::~CControllerItem() {
	if (owner != NULL) {
		owner->Release();
		owner = NULL;
	}
	_InterlockedDecrement(&g_inputObjectCount);
}

// Address: 0x001663E0
// Status: matching
// A new item with the same description.
HRESULT __stdcall CControllerItem::Clone(IUnknown * * out) {
	if (this->description.dwSize == sizeof(ControllerItemDescription)) {
		if (out != NULL) {
			CControllerItem * item = new CControllerItem(NULL);
			if (item == NULL) {
				return E_OUTOFMEMORY;
			}
			HRESULT hr = item->SetDescription(&this->description);
			if (hr >= 0) {
				item->AddRef();
				*out = (IUnknown *)item;
			}
			item->Release();
			return hr;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}
