// CompileFlags: /Ogityb2 /GF /GX /Gy
/* JSRF Decompilation: MUSASHI/CGamepad.cpp
A pad as a device of DirectInput, over XInput (CGamepad.hpp).
*/

#include "fold_CGamepad.h"
#include "CGamepad.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

#define GAMEPAD_DPAD (XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_LEFT | XINPUT_GAMEPAD_DPAD_RIGHT)

HRESULT __stdcall CGamepad::Unacquire() {
	return handle != NULL ? S_OK : DIERR_NOTINITIALIZED;
}

HRESULT __stdcall CGamepad::CreateEffect(REFGUID rguid, const DIEFFECT * effect, IDirectInputEffect * * out, IUnknown * outer) {
	return E_NOTIMPL;
}

HRESULT __stdcall CGamepad::GetEffectInfo(DIEFFECTINFO * info, REFGUID rguid) {
	return E_NOTIMPL;
}

HRESULT __stdcall CGamepad::SendForceFeedbackCommand(DWORD flags) {
	return E_NOTIMPL;
}

HRESULT __stdcall CGamepad::SendDeviceData(DWORD size, const DIDEVICEOBJECTDATA * data, DWORD * count, DWORD flags) {
	return E_NOTIMPL;
}

HRESULT __stdcall CGamepad::SetActionMap(DIACTIONFORMAT * format, const char * userName, DWORD flags) {
	return E_NOTIMPL;
}

HRESULT __stdcall CGamepad::GetImageInfo(DIDEVICEIMAGEINFOHEADER * header) {
	return E_NOTIMPL;
}

// Address: 0x00166CA0
// Status: matching
ULONG __stdcall CGamepad::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		delete this;
		return 0;
	}
	return this->refCnt;
}

// Address: 0x00166CD0
// Status: matching
// Opens the pad in the port and describes it as DirectInput does: the name and the type from XInput's subtype, the
// axes, buttons and hats from its capabilities.
HRESULT __stdcall CGamepad::OpenDevice() {
	HRESULT hr;
	if (this->handle != NULL) {
		hr = S_OK;
		return hr;
	} else {
		this->handle = XInputOpen(&XDEVICE_TYPE_GAMEPAD_TABLE, this->port, 0, NULL);
		if (this->handle != NULL) {
			DWORD error = XInputGetCapabilities(this->handle, &this->capabilities);
			if (error == ERROR_SUCCESS) {
				DWORD subtype = this->capabilities.SubType;
				DWORD type = MAKEWORD(0x80, subtype);
				memset(&this->instance, 0, sizeof(this->instance));
				this->instance.guidInstance.Data1 = (DWORD)this->manager;
				this->instance.dwSize = sizeof(DIDEVICEINSTANCE);
				this->instance.dwDevType = type;
				this->instance.guidInstance.Data2 = (WORD)(this->port + 1);
				this->instance.guidProduct.Data1 = subtype;
				*(DWORD *)&this->instance.guidProduct.Data2 = XDEVICE_TYPE_GAMEPAD->Reserved[0];
				switch (subtype) {
				case XINPUT_DEVSUBTYPE_GC_GAMEPAD:
					sprintf(this->instance.tszInstanceName, "Gamepad %ld", this->port + 1);
					lstrcpyA(this->instance.tszProductName, "Microsoft Xbox Standard game pad");
					break;
				case XINPUT_DEVSUBTYPE_GC_GAMEPAD_ALT:
					sprintf(this->instance.tszInstanceName, "Gamepad %ld", this->port + 1);
					lstrcpyA(this->instance.tszProductName, "Microsoft Xbox Alternative game pad");
					break;
				case XINPUT_DEVSUBTYPE_GC_WHEEL:
					sprintf(this->instance.tszInstanceName, "Wheel %ld", this->port + 1);
					lstrcpyA(this->instance.tszProductName, "Microsoft Xbox Standard Wheel");
					break;
				case XINPUT_DEVSUBTYPE_GC_ARCADE_STICK:
					sprintf(this->instance.tszInstanceName, "ArcadeStick %ld", this->port + 1);
					lstrcpyA(this->instance.tszProductName, "Microsoft Xbox Arcade Stick");
					break;
				case XINPUT_DEVSUBTYPE_GC_DIGITAL_ARCADE_STICK:
					sprintf(this->instance.tszInstanceName, "DigitalArcadeStick %ld", this->port + 1);
					lstrcpyA(this->instance.tszProductName, "Microsoft Xbox Digital Arcade Stick");
					break;
				case XINPUT_DEVSUBTYPE_GC_FLIGHT_STICK:
					sprintf(this->instance.tszInstanceName, "FlightStick %ld", this->port + 1);
					lstrcpyA(this->instance.tszProductName, "Microsoft Xbox Flight Stick");
					break;
				case XINPUT_DEVSUBTYPE_GC_SNOWBOARD:
					sprintf(this->instance.tszInstanceName, "SnowBoard %ld", this->port + 1);
					lstrcpyA(this->instance.tszProductName, "Microsoft Xbox Snow Board");
					break;
				default:
					sprintf(this->instance.tszInstanceName, "Unknown %ld", this->port + 1);
					lstrcpyA(this->instance.tszProductName, "Unknown Device");
					break;
				}
				this->instance.guidFFDriver = GUID_NULL;
				this->instance.wUsagePage = 0;
				this->instance.wUsage = 0;
	
				memset(&this->caps, 0, sizeof(this->caps));
				WORD buttons = this->capabilities.In.Gamepad.wButtons;
				this->caps.dwSize = sizeof(DIDEVCAPS);
				this->caps.dwFlags = 0;
				this->caps.dwDevType = type;
				this->caps.dwAxes = 0;
				this->caps.dwButtons = 0;
				this->caps.dwPOVs = 0;
				this->caps.dwFFSamplePeriod = 0;
				this->caps.dwFFMinTimeResolution = 0;
				this->caps.dwFirmwareRevision = 0;
				this->caps.dwHardwareRevision = 0;
				this->caps.dwFFDriverVersion = 0;
				if ((buttons & GAMEPAD_DPAD) != 0) {
					this->caps.dwPOVs = 1;
				}
				if ((buttons & XINPUT_GAMEPAD_START) != 0) {
					this->caps.dwButtons = 1;
				}
				if ((buttons & XINPUT_GAMEPAD_BACK) != 0) {
					this->caps.dwButtons++;
				}
				if ((buttons & XINPUT_GAMEPAD_LEFT_THUMB) != 0) {
					this->caps.dwButtons++;
				}
				if ((buttons & XINPUT_GAMEPAD_RIGHT_THUMB) != 0) {
					this->caps.dwButtons++;
				}
				for (int i = 0; i < 8; i++) {
					if (this->capabilities.In.Gamepad.bAnalogButtons[i] > XINPUT_GAMEPAD_MAX_CROSSTALK) {
						this->caps.dwButtons++;
					}
				}
				if (this->capabilities.In.Gamepad.sThumbLX != 0) {
					this->caps.dwAxes = 1;
				}
				if (this->capabilities.In.Gamepad.sThumbLY != 0) {
					this->caps.dwAxes++;
				}
				if (this->capabilities.In.Gamepad.sThumbRX != 0) {
					this->caps.dwAxes++;
				}
				if (this->capabilities.In.Gamepad.sThumbRY != 0) {
					this->caps.dwAxes++;
				}
				this->objectCount = sizeof(g_gamepadObjects) / sizeof(g_gamepadObjects[0]);
				this->objects = g_gamepadObjects;
				for (UINT n = 0; n < this->objectCount; n++) {
					const DIDEVICEOBJECTINSTANCE * object = &this->objects[n];
					if (DIDFT_GETTYPE(object->dwType) == DIDFT_AXIS) {
						this->axes[DIDFT_GETINSTANCE(object->dwType)].object = object;
					}
				}
				hr = S_OK;
			} else {
				HRESULT ret = HRESULT_FROM_WIN32(error);
				if (ret < 0) {
					XInputClose(this->handle);
					this->handle = NULL;
				}
				hr = ret;
			}
			return hr;
		} else {
			hr = HRESULT_FROM_WIN32(GetLastError());
			return hr;
		}
	}
}

// Address: 0x001670B0
// Status: matching
// rguid is the id that CDirectInput8 makes, a GamepadId.
HRESULT __stdcall CGamepad::Initialize(DWORD hinst, DWORD version, REFGUID rguid) {
	const GamepadId * ident = (const GamepadId *)&rguid;
	HRESULT hr;
	if (this->handle != NULL) {
		return CO_E_ALREADYINITIALIZED;
	}
	if (version == DIRECTINPUT_VERSION && ident->manager != NULL && ident->index != 0) {
		this->manager = ident->manager;
		this->port = ident->index - 1;
		hr = OpenDevice();
	} else if (version > DIRECTINPUT_VERSION) {
		hr = DIERR_OLDDIRECTINPUTVERSION;
	} else {
		hr = E_FAIL;
	}
	return hr;
}

// Address: 0x00167110
// Status: matching
// Calls back for each object whose type is in flags until the callback stops it. DIDFT_ALL, which CInputDevice asks
// with, is 0 and finds none.
HRESULT __stdcall CGamepad::EnumObjects(LPDIENUMDEVICEOBJECTSCALLBACK callback, void * ref, DWORD flags) {
	if (this->handle != NULL) {
		if (callback != NULL) {
			for (UINT i = 0; i < this->objectCount; i++) {
				if ((flags & this->objects[i].dwType) != 0 && callback(&this->objects[i], ref) == 0) {
					break;
				}
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return DIERR_NOTINITIALIZED;
}

// Address: 0x00167180
// Status: matching
// Sends the speeds of the motors when they changed, reads the pad and gives its state as DirectInput does: the
// vertical axes point down, the analog buttons go from 0 to 255, the direction pad is a hat. An axis within its dead
// zone is at rest; then it is scaled to its range. The event is set when the X axis moved or the pad is lost.
HRESULT __stdcall CGamepad::Poll() {
	HRESULT result;
	XINPUT_STATE xstate;
	if (this->handle != NULL) {
		if (memcmp(&this->feedback[0].Rumble, &this->feedback[1].Rumble, sizeof(XINPUT_RUMBLE)) != 0 && this->feedback[0].Header.dwStatus != ERROR_IO_PENDING) {
			this->feedback[0].Rumble = this->feedback[1].Rumble;
			XInputSetState(this->handle, &this->feedback[0]);
		}
		DWORD error = XInputPoll(this->handle);
		if (error == ERROR_SUCCESS) {
			result = S_OK;
		} else {
			result = HRESULT_FROM_WIN32(error);
		}
		if (result >= 0) {
			error = XInputGetState(this->handle, &xstate);
			if (error == ERROR_SUCCESS) {
				result = S_OK;
			} else {
				result = HRESULT_FROM_WIN32(error);
			}
		}
		if (result >= 0) {
			this->previousState = this->state;
			memset(&this->state, 0, sizeof(this->state));
			if (xstate.Gamepad.sThumbLX != 0) {
				this->state.lX = xstate.Gamepad.sThumbLX;
			}
			if (xstate.Gamepad.sThumbLY != 0) {
				this->state.lY = -xstate.Gamepad.sThumbLY;
			}
			if (xstate.Gamepad.sThumbRX != 0) {
				this->state.rglSlider[0] = xstate.Gamepad.sThumbRX;
			}
			if (xstate.Gamepad.sThumbRY != 0) {
				this->state.rglSlider[1] = -xstate.Gamepad.sThumbRY;
			}
			for (int i = 0; i < 8; i++) {
				if (xstate.Gamepad.bAnalogButtons[i] > XINPUT_GAMEPAD_MAX_CROSSTALK) {
					this->state.rgbButtons[i] = ((xstate.Gamepad.bAnalogButtons[i] - XINPUT_GAMEPAD_MAX_CROSSTALK) * 0xff) / (0xff - XINPUT_GAMEPAD_MAX_CROSSTALK);
				}
			}
			if ((xstate.Gamepad.wButtons & XINPUT_GAMEPAD_START) != 0) {
				this->state.rgbButtons[8] = 0x80;
			}
			if ((xstate.Gamepad.wButtons & XINPUT_GAMEPAD_BACK) != 0) {
				this->state.rgbButtons[9] = 0x80;
			}
			if ((xstate.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_THUMB) != 0) {
				this->state.rgbButtons[10] = 0x80;
			}
			if ((xstate.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) != 0) {
				this->state.rgbButtons[11] = 0x80;
			}
			if ((xstate.Gamepad.wButtons & GAMEPAD_DPAD) == XINPUT_GAMEPAD_DPAD_UP) {
				this->state.rgdwPOV[0] = 0;
			} else if ((xstate.Gamepad.wButtons & GAMEPAD_DPAD) == XINPUT_GAMEPAD_DPAD_DOWN) {
				this->state.rgdwPOV[0] = 180 * DI_DEGREES;
			} else if ((xstate.Gamepad.wButtons & GAMEPAD_DPAD) == XINPUT_GAMEPAD_DPAD_RIGHT) {
				this->state.rgdwPOV[0] = 90 * DI_DEGREES;
			} else if ((xstate.Gamepad.wButtons & GAMEPAD_DPAD) == XINPUT_GAMEPAD_DPAD_LEFT) {
				this->state.rgdwPOV[0] = 270 * DI_DEGREES;
			} else if ((xstate.Gamepad.wButtons & GAMEPAD_DPAD) == (XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_RIGHT)) {
				this->state.rgdwPOV[0] = 45 * DI_DEGREES;
			} else if ((xstate.Gamepad.wButtons & GAMEPAD_DPAD) == (XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_RIGHT)) {
				this->state.rgdwPOV[0] = 135 * DI_DEGREES;
			} else if ((xstate.Gamepad.wButtons & GAMEPAD_DPAD) == (XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_LEFT)) {
				this->state.rgdwPOV[0] = 315 * DI_DEGREES;
			} else {
				this->state.rgdwPOV[0] = (xstate.Gamepad.wButtons & GAMEPAD_DPAD) == (XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_LEFT) ? 225 * DI_DEGREES : -1;
			}
			this->state.rgdwPOV[1] = -1;
			this->state.rgdwPOV[2] = -1;
			this->state.rgdwPOV[3] = -1;
			for (int i = 0; i < 8; i++) {
				AxisInfo * axis = &this->axes[i];
				if (axis->object != NULL) {
					LONG * value = (LONG *)((BYTE *)&this->state + axis->object->dwOfs);
					LONG magnitude = abs(*value);
					if (magnitude < (LONG)((axis->deadzone * 0x7fff) / 10000)) {
						*value = 0;
					}
					if (axis->max > axis->min) {
						*value = ((axis->max - axis->min) * (*value + 0x8000)) / 0xffff + axis->min;
					}
				}
			}
			if (this->eventHandle != NULL && this->state.lX != this->previousState.lX) {
				SetEvent(this->eventHandle);
			}
		} else if (this->lastResult >= 0 && this->eventHandle != NULL) {
			SetEvent(this->eventHandle);
		}
		this->lastResult = result;
		return result;
	}
	return DIERR_NOTINITIALIZED;
}

HRESULT __stdcall CGamepad::WriteEffectToFile(const char * fileName, DWORD count, DIFILEEFFECT * effects, DWORD flags) {
	return E_NOTIMPL;
}

HRESULT __stdcall CGamepad::EnumEffectsInFile(const char * fileName, void * callback, void * ref, DWORD flags) {
	return E_NOTIMPL;
}

// Address: 0x001675A0
// Status: matching
// size must be that of the data format.
HRESULT __stdcall CGamepad::GetDeviceState(DWORD size, void * data) {
	if (this->handle != NULL) {
		UINT length = this->dataFormat.dwDataSize;
		if (size == length) {
			memcpy(data, &this->state, length);
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return DIERR_NOTINITIALIZED;
}

// Address: 0x001675F0
// Status: matching
HRESULT __stdcall CGamepad::GetCapabilities(DIDEVCAPS * caps) {
	if (this->handle != NULL) {
		if (caps != NULL && caps->dwSize == sizeof(DIDEVCAPS)) {
			*caps = this->caps;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return DIERR_NOTINITIALIZED;
}

// Address: 0x00167630
// Status: matching
HRESULT __stdcall CGamepad::GetDeviceInfo(DIDEVICEINSTANCE * instance) {
	if (this->handle != NULL) {
		if (instance != NULL && instance->dwSize == sizeof(DIDEVICEINSTANCE)) {
			*instance = this->instance;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return DIERR_NOTINITIALIZED;
}

HRESULT __stdcall CGamepad::EnumCreatedEffectObjects(void * callback, void * ref, DWORD flags) {
	return E_NOTIMPL;
}

// Address: 0x00167670
// Status: matching
HRESULT __stdcall CGamepad::SetDataFormat(const DIDATAFORMAT * format) {
	if (this->handle != NULL) {
		if (format != NULL && format->dwSize == sizeof(DIDATAFORMAT)) {
			this->dataFormat = *format;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return DIERR_NOTINITIALIZED;
}

// Address: 0x001676B0
// Status: matching
// The range and the dead zone of one axis and the speeds of the motors. DIPH_BYID looks for the offset too, where
// DirectInput has the object's type and instance.
HRESULT __stdcall CGamepad::GetProperty(REFGUID rguidProp, DIPROPHEADER * header) {
	HRESULT hr;
	if (this->handle != NULL) {
		if (header->dwHeaderSize == sizeof(DIPROPHEADER)) {
			if (&rguidProp == &DIPROP_RANGE && header->dwSize == sizeof(DIPROPRANGE)) {
				DIPROPRANGE * range = (DIPROPRANGE *)header;
				if (header->dwHow == DIPH_DEVICE) {
					hr = E_INVALIDARG;
				} else if (header->dwHow == DIPH_BYID) {
					const DIDEVICEOBJECTINSTANCE * object = NULL;
					for (UINT i = 0; i < this->objectCount; i++) {
						if (this->objects[i].dwOfs == header->dwObj) {
							object = &this->objects[i];
							break;
						}
					}
					if (object != NULL && DIDFT_GETTYPE(object->dwType) == DIDFT_AXIS) {
						const AxisInfo * axis = &this->axes[DIDFT_GETINSTANCE(object->dwType)];
						range->lMin = axis->min;
						range->lMax = axis->max;
						hr = S_OK;
					} else {
						hr = DIERR_NOTFOUND;
					}
				} else if (header->dwHow == DIPH_BYOFFSET) {
					DWORD obj = header->dwObj;
					hr = DIERR_NOTFOUND;
					const AxisInfo * axis;
					UINT i;
					for (i = 0, axis = this->axes; i < 8; i++, axis++) {
						if (axis->object->dwOfs == obj) {
							range->lMin = axis->min;
							range->lMax = axis->max;
							hr = S_OK;
							break;
						}
					}
				} else {
					hr = E_INVALIDARG;
				}
			} else if (&rguidProp == &DIPROP_DEADZONE && header->dwSize == sizeof(DIPROPDWORD)) {
				DIPROPDWORD * prop = (DIPROPDWORD *)header;
				if (header->dwHow == DIPH_DEVICE) {
					hr = E_INVALIDARG;
				} else if (header->dwHow == DIPH_BYID) {
					const DIDEVICEOBJECTINSTANCE * object = NULL;
					for (UINT i = 0; i < this->objectCount; i++) {
						if (this->objects[i].dwOfs == header->dwObj) {
							object = &this->objects[i];
							break;
						}
					}
					if (object != NULL && DIDFT_GETTYPE(object->dwType) == DIDFT_AXIS) {
						prop->dwData = this->axes[DIDFT_GETINSTANCE(object->dwType)].deadzone;
						hr = S_OK;
					} else {
						hr = DIERR_NOTFOUND;
					}
				} else if (header->dwHow == DIPH_BYOFFSET) {
					DWORD obj = header->dwObj;
					hr = DIERR_NOTFOUND;
					const AxisInfo * axis;
					UINT i;
					for (i = 0, axis = this->axes; i < 8; i++, axis++) {
						if (axis->object->dwOfs == obj) {
							prop->dwData = axis->deadzone;
							hr = S_OK;
							break;
						}
					}
				} else {
					hr = E_INVALIDARG;
				}
			} else if (&rguidProp == &g_rumbleProperty && header->dwSize == sizeof(DIPROPRANGE)) {
				DIPROPRANGE * range = (DIPROPRANGE *)header;
				range->lMin = this->feedback[1].Rumble.wLeftMotorSpeed * 10000 / 0xffff;
				range->lMax = this->feedback[1].Rumble.wRightMotorSpeed * 10000 / 0xffff;
				hr = S_OK;
			} else {
				hr = E_INVALIDARG;
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = DIERR_NOTINITIALIZED;
	}
	return hr;
}

HRESULT __stdcall CGamepad::BuildActionMap(DIACTIONFORMAT * format, const char * userName, DWORD flags) {
	return E_NOTIMPL;
}

// Address: 0x001678F0
// Status: matching
// As GetProperty; DIPH_DEVICE sets all axes.
HRESULT __stdcall CGamepad::SetProperty(REFGUID rguidProp, const DIPROPHEADER * header) {
	HRESULT hr;
	if (this->handle != NULL) {
		if (header->dwHeaderSize == sizeof(DIPROPHEADER)) {
			if (&rguidProp == &DIPROP_RANGE && header->dwSize == sizeof(DIPROPRANGE)) {
				const DIPROPRANGE * range = (const DIPROPRANGE *)header;
				if (range->lMax < range->lMin) {
					hr = E_INVALIDARG;
				} else if (header->dwHow == DIPH_DEVICE) {
					if (header->dwObj != 0) {
						hr = E_INVALIDARG;
					} else {
						for (UINT i = 0; i < 8; i++) {
							this->axes[i].min = range->lMin;
							this->axes[i].max = range->lMax;
						}
						hr = S_OK;
					}
				} else if (header->dwHow == DIPH_BYID) {
					const DIDEVICEOBJECTINSTANCE * object = NULL;
					for (UINT i = 0; i < this->objectCount; i++) {
						if (this->objects[i].dwOfs == header->dwObj) {
							object = &this->objects[i];
							break;
						}
					}
					if (object != NULL && DIDFT_GETTYPE(object->dwType) == DIDFT_AXIS) {
						AxisInfo * axis = &this->axes[DIDFT_GETINSTANCE(object->dwType)];
						axis->min = range->lMin;
						axis->max = range->lMax;
						hr = S_OK;
					} else {
						hr = DIERR_NOTFOUND;
					}
				} else if (header->dwHow == DIPH_BYOFFSET) {
					DWORD obj = header->dwObj;
					hr = DIERR_NOTFOUND;
					AxisInfo * axis;
					UINT i;
					for (i = 0, axis = this->axes; i < 8; i++, axis++) {
						if (axis->object->dwOfs == obj) {
							axis->min = range->lMin;
							axis->max = range->lMax;
							hr = S_OK;
							break;
						}
					}
				} else {
					hr = E_INVALIDARG;
				}
			} else if (&rguidProp == &DIPROP_DEADZONE && header->dwSize == sizeof(DIPROPDWORD)) {
				const DIPROPDWORD * prop = (const DIPROPDWORD *)header;
				if (header->dwHow == DIPH_DEVICE) {
					if (header->dwObj != 0) {
						hr = E_INVALIDARG;
					} else {
						for (UINT i = 0; i < 8; i++) {
							this->axes[i].deadzone = prop->dwData;
						}
						hr = S_OK;
					}
				} else if (header->dwHow == DIPH_BYID) {
					const DIDEVICEOBJECTINSTANCE * object = NULL;
					for (UINT i = 0; i < this->objectCount; i++) {
						if (this->objects[i].dwOfs == header->dwObj) {
							object = &this->objects[i];
							break;
						}
					}
					if (object != NULL && DIDFT_GETTYPE(object->dwType) == DIDFT_AXIS) {
						this->axes[DIDFT_GETINSTANCE(object->dwType)].deadzone = prop->dwData;
						hr = S_OK;
					} else {
						hr = DIERR_NOTFOUND;
					}
				} else if (header->dwHow == DIPH_BYOFFSET) {
					DWORD obj = header->dwObj;
					hr = DIERR_NOTFOUND;
					AxisInfo * axis;
					UINT i;
					for (i = 0, axis = this->axes; i < 8; i++, axis++) {
						if (axis->object->dwOfs == obj) {
							axis->deadzone = prop->dwData;
							hr = S_OK;
							break;
						}
					}
				} else {
					hr = E_INVALIDARG;
				}
			} else if (&rguidProp == &g_rumbleProperty && header->dwSize == sizeof(DIPROPRANGE)) {
				const DIPROPRANGE * range = (const DIPROPRANGE *)header;
				this->feedback[1].Rumble.wLeftMotorSpeed = (WORD)((range->lMin * 0xffff) / 10000);
				this->feedback[1].Rumble.wRightMotorSpeed = (WORD)((range->lMax * 0xffff) / 10000);
				hr = S_OK;
			} else {
				hr = E_INVALIDARG;
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = DIERR_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00167C30
// Status: matching
// Poll sets the event.
HRESULT __stdcall CGamepad::SetEventNotification(HANDLE event) {
	if (this->handle != NULL) {
		this->eventHandle = event;
		return S_OK;
	}
	return DIERR_NOTINITIALIZED;
}

// Address: 0x00167C50
// Status: matching
HRESULT __stdcall CGamepad::SetCooperativeLevel(DWORD hwnd, DWORD flags) {
	return this->handle != NULL ? S_OK : DIERR_NOTINITIALIZED;
}

// Address: 0x00167C70
// Status: matching
HRESULT __stdcall CGamepad::GetObjectInfo(DIDEVICEOBJECTINSTANCE * instance, DWORD object, DWORD how) {
	return this->handle != NULL ? S_OK : DIERR_NOTINITIALIZED;
}

// Address: 0x00167C90
// Status: matching
HRESULT __stdcall CGamepad::Acquire() {
	return this->handle != NULL ? S_OK : DIERR_NOTINITIALIZED;
}

// Address: 0x00167CB0
// Status: matching
// Symbol: ?RunControlPanel@CGamepad@@UAGJKK@Z
HRESULT __stdcall CGamepad::RunControlPanel(DWORD hwndOwner, DWORD flags) {
	return E_NOTIMPL;
}

// Address: 0x00167CC0
// Status: matching
HRESULT __stdcall CGamepad::GetDeviceData(DWORD size, DIDEVICEOBJECTDATA * data, DWORD * count, DWORD flags) {
	return E_NOTIMPL;
}

HRESULT __stdcall CGamepad::GetForceFeedbackState(DWORD * state) {
	return E_NOTIMPL;
}

HRESULT __stdcall CGamepad::Escape(DIEFFESCAPE * escape) {
	return E_NOTIMPL;
}

HRESULT __stdcall CGamepad::EnumEffects(void * callback, void * ref, DWORD type) {
	return E_NOTIMPL;
}

// Address: 0x00167CD0
// Status: matching
HRESULT __stdcall CGamepad::QueryInterface(REFIID riid, void * * out) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IDirectInputDevice8)) {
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

// Address: 0x00167D60
// Status: matching
CGamepad::CGamepad(IUnknown * outer)
 : outer(outer), refCnt(1), unused_0x0C(0), unused_0x10(0), handle(NULL), manager(NULL), port(0), objectCount(0), objects(NULL), eventHandle(NULL), lastResult(DIERR_NOTINITIALIZED) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	memset(&this->instance, 0, sizeof(this->instance));
	memset(&this->caps, 0, sizeof(this->caps));
	memset(&this->dataFormat, 0, sizeof(this->dataFormat));
	memset(&this->capabilities, 0, sizeof(this->capabilities));
	memset(&this->state, 0, sizeof(this->state) + sizeof(this->previousState));
	memset(this->axes, 0, sizeof(this->axes));
	memset(this->feedback, 0, sizeof(this->feedback));
	_InterlockedIncrement((long *)&g_directInputCount);
}

// Address: 0x00167E20
// Status: matching
CGamepad::~CGamepad() {
	if (handle != NULL) {
		XInputClose(handle);
	}
	if (outer != NULL) {
		outer->Release();
		outer = NULL;
	}
	_InterlockedDecrement((long *)&g_directInputCount);
}

ULONG __stdcall CGamepad::AddRef() {
	return _InterlockedIncrement((long *)&refCnt);
}

extern const DIDATAFORMAT g_joystickDataFormat;

// Address: 0x001E21D0
const DIDEVICEOBJECTINSTANCE g_gamepadObjects[17] = {
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02e0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_X, DIDFT_AXIS | DIDFT_MAKEINSTANCE(0), 0, "ThumbLX" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02e1, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_Y, DIDFT_AXIS | DIDFT_MAKEINSTANCE(1), 0, "ThumbLY" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02e4, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_SLIDER(0), DIDFT_AXIS | DIDFT_MAKEINSTANCE(2), 0, "ThumbRX" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02e4, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_SLIDER(1), DIDFT_AXIS | DIDFT_MAKEINSTANCE(3), 0, "ThumbRY" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(0), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(0), 0, "A Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(1), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(1), 0, "B Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(2), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(2), 0, "X Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(3), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(3), 0, "Y Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(4), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(4), 0, "Black Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(5), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(5), 0, "White Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(6), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(6), 0, "Left Trigger" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(7), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(7), 0, "Right Trigger" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(8), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(8), 0, "Start Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(9), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(9), 0, "Back Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(10), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(10), 0, "Left Thumb Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_BUTTON(11), DIDFT_BUTTON | DIDFT_MAKEINSTANCE(11), 0, "Left Thumb Button" },
	{ sizeof(DIDEVICEOBJECTINSTANCE), { 0xa36d02f0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } }, DIJOFS_POV(0), DIDFT_POV | DIDFT_MAKEINSTANCE(0), 0, "POV" }
};
