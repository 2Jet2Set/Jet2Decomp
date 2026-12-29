// CompileFlags: /Ogityb2 /GF /GX /Gy
/* JSRF Decompilation: MUSASHI/CInputTracker.cpp
MUSASHI, object 0x00165570-0x00165E8E: the input state tracker CInputTracker of a device of the
input wrapper, see CInputTracker.hpp.
*/

#include "fold_CInputTracker.h"
#include "CInputTracker.hpp"

// Address: 0x00165570
// Status: matching
// Release: the last reference deletes the object through the scalar deleting destructor.
ULONG __stdcall CInputTracker::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		delete this;
		return 0;
	}
	return this->refCnt;
}

// Address: 0x001655A0
// Status: matching
// The size of the second buffer of a device by its type: 0x12 (mouse) 0x1C, 0x13 (keyboard)
// 0x400, anything else (joystick) 0xB0.
HRESULT __stdcall GetCountersSize(DWORD type, DWORD * size) {
	switch ((BYTE)type) {
	case 0x12:
		*size = 0x1c;
		return S_OK;
	case 0x13:
		*size = 0x400;
		return S_OK;
	default:
		*size = 0xb0;
		return S_OK;
	}
}

// Address: 0x001655E0
// Status: matching
// Initialize: asks the device for its type, capabilities and the size of its state.
HRESULT __stdcall CInputTracker::AttachDevice(CInputDevice * device) {
	if (this->device != NULL) {
		return CO_E_ALREADYINITIALIZED;
	}
	HRESULT hr;
	if (device != NULL) {
		hr = device->GetDeviceCaps(&this->devType, &this->caps);
		if (hr >= 0) {
			DIDATAFORMAT format;
			hr = device->GetDataFormat(&format);
			if (hr >= 0) {
				this->dataSize = format.dwDataSize;
				hr = GetCountersSize(this->caps.dwDevType, &this->countersSize);
				if (hr >= 0) {
					this->device = device;
				}
			}
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}

// AddRef: the shared library body 0x00177FE0.
ULONG __stdcall CInputTracker::AddRef() {
	return _InterlockedIncrement((long *)&refCnt);
}

// Address: 0x00165670
// Status: matching
HRESULT __stdcall CInputTracker::GetTrackerInfo(TrackerInfo * info) {
	if (info != NULL) {
		info->devType = this->devType;
		info->dataSize = this->dataSize;
		info->countersSize = this->countersSize;
		info->state = (BYTE *)&this->state;
		info->held = this->held;
		info->doublePress = this->doublePress;
		info->idleFrames = this->idleFrames;
		return S_OK;
	}
	return E_INVALIDARG;
}

// The counting rules of the tracker, shared by the three update functions. They are macros
// because the original has them expanded in each loop and the register allocation of the
// functions depends on it (inline functions with the same text gave a different frame). A held
// count goes up from 1 while the input is down, becomes its negative in the frame after release
// and then 0; any of that clears `idle`. The count is read in each branch, not into a temporary
// first: that is what makes VC7 load the input byte into a register (`mov dl, [..]; test dl, dl`)
// and the count after the test, as the original does. `idle` is cleared in each of the three branches that count:
// with one store behind the first two, `idle` comes after the held pointer when the registers are given out and
// stays in memory, where the original has it in bl and makes the held pointer again at each use.
#define TRACK_HELD(count, down) \
	do { \
		if (down) { \
			if ((count) > 0) { \
				(count)++; \
				idle = false; \
			} else { \
				(count) = 1; \
				idle = false; \
			} \
		} else if ((count) > 0) { \
			(count) = -(count); \
			idle = false; \
		} else { \
			(count) = 0; \
		} \
	} while (0)

// The double press count follows the held count: it starts at the press (1, or the negative of its
// value on a second press), counts on while held and falls back to 0 past the double press time.
#define TRACK_DOUBLE_PRESS(doublePress, held, doublePressTime) \
	do { \
		if ((held) == 1) { \
			if ((doublePress) != 0) { \
				(doublePress) = -(doublePress); \
			} else { \
				(doublePress) = 1; \
			} \
		} else if ((doublePress) > 0) { \
			(doublePress)++; \
			if ((doublePress) > (doublePressTime)) { \
				(doublePress) = 0; \
			} \
		} else { \
			(doublePress) = 0; \
		} \
	} while (0)

// Address: 0x001656D0
// Status: matching
// The state is read through a local, as in the two other update functions. The loop bodies are for loops and the
// zero fill a loop that VC7 turns into rep stosd.
// Joystick: the same counting for the buttons, axes, sliders and hats of a DIJOYSTATE2.
HRESULT __stdcall CInputTracker::TrackJoystick() {
	int * held = this->held;
	const DeviceState * state = &this->state;
	int * doublePress = this->doublePress;
	bool idle = true;
	UINT i;
	// the 32 buttons (held[12..43])
	for (i = 0; i < this->caps.dwButtons; i++) {
		TRACK_HELD(held[12 + i], state->joystick.rgbButtons[i] != 0);
	}
	for (; i < 32; i++) {
		held[12 + i] = 0;
	}
	for (UINT j = 0; j < 32; j++) {
		TRACK_DOUBLE_PRESS(doublePress[12 + j], held[12 + j], this->doublePressTime);
	}
	// the axes (held[0..5])
	for (i = 0; i < this->caps.dwAxes; i++) {
		TRACK_HELD(held[i], (&state->joystick.lX)[i] != 0);
	}
	for (; i < 6; i++) {
		held[i] = 0;
	}
	for (UINT j = 0; j < 6; j++) {
		TRACK_DOUBLE_PRESS(doublePress[j], held[j], this->doublePressTime);
	}
	// the two sliders (held[6..7]), whatever the capabilities say
	for (UINT j = 0; j < 2; j++) {
		TRACK_HELD(held[6 + j], state->joystick.rglSlider[j] != 0);
	}
	for (UINT j = 0; j < 2; j++) {
		TRACK_DOUBLE_PRESS(doublePress[6 + j], held[6 + j], this->doublePressTime);
	}
	// the hats (held[8..11]): down unless the value is the centered 0xFFFF
	for (i = 0; i < this->caps.dwPOVs; i++) {
		TRACK_HELD(held[8 + i], (WORD)state->joystick.rgdwPOV[i] != 0xFFFF);
	}
	for (; i < 4; i++) {
		held[8 + i] = 0;
	}
	for (UINT j = 0; j < 4; j++) {
		TRACK_DOUBLE_PRESS(doublePress[8 + j], held[8 + j], this->doublePressTime);
	}
	if (idle) {
		if (this->idleFrames < 0xFFFFFFFF) {
			this->idleFrames++;
		}
	} else {
		this->idleFrames = 0;
	}
	return S_OK;
}

// Address: 0x001659E0
// Status: matching
// The keys are read through a pointer to the state (`[i + this]` addressing).
// Keyboard: counts the frames each of the 256 keys has been held.
HRESULT __stdcall CInputTracker::TrackKeyboard() {
	int * held = this->held;
	const DeviceState * state = &this->state;
	int * doublePress = this->doublePress;
	bool idle = true;
	for (UINT i = 0; i < 0x100; i++) {
		TRACK_HELD(held[i], state->keys[i] != 0);
	}
	for (UINT j = 0; j < 0x100; j++) {
		TRACK_DOUBLE_PRESS(doublePress[j], held[j], this->doublePressTime);
	}
	if (idle) {
		if (this->idleFrames < 0xFFFFFFFF) {
			this->idleFrames++;
		}
	} else {
		this->idleFrames = 0;
	}
	return S_OK;
}

// Address: 0x00165AB0
// Status: matching
// Mouse: the same counting for the buttons and the three axes.
HRESULT __stdcall CInputTracker::TrackMouse() {
	int * held = this->held;
	const DeviceState * state = &this->state;
	int * doublePress = this->doublePress;
	bool idle = true;
	UINT i;
	for (i = 0; i < this->caps.dwButtons; i++) {
		TRACK_HELD(held[3 + i], state->mouse.rgbButtons[i] != 0);
	}
	for (; i < 4; i++) {
		held[3 + i] = 0;
	}
	for (UINT j = 0; j < 4; j++) {
		TRACK_DOUBLE_PRESS(doublePress[3 + j], held[3 + j], this->doublePressTime);
	}
	for (i = 0; i < this->caps.dwAxes; i++) {
		TRACK_HELD(held[i], (&state->mouse.lX)[i] != 0);
	}
	for (; i < 3; i++) {
		held[i] = 0;
	}
	for (UINT j = 0; j < 3; j++) {
		TRACK_DOUBLE_PRESS(doublePress[j], held[j], this->doublePressTime);
	}
	if (idle) {
		if (this->idleFrames < 0xFFFFFFFF) {
			this->idleFrames++;
		}
	} else {
		this->idleFrames = 0;
	}
	return S_OK;
}

// Address: 0x00165C70
// Status: matching
// Update: takes the state of the device and counts the frames by the type of the device.
HRESULT __stdcall CInputTracker::UpdateState(const void * state) {
	if (state != NULL) {
		memcpy(&this->state, state, this->dataSize);
		switch ((BYTE)this->caps.dwDevType) {
		case 0x12:
			return TrackMouse();
		case 0x13:
			return TrackKeyboard();
		default:
			return TrackJoystick();
		}
	}
	return E_INVALIDARG;
}

// Address: 0x00165CD0
// Status: matching
// The frames within which a second press is a double press (0 gives the default, 0x14).
HRESULT __stdcall CInputTracker::SetDoublePressTime(DWORD doublePressTime) {
	if (doublePressTime == 0) {
		doublePressTime = 0x14;
	}
	this->doublePressTime = doublePressTime;
	return S_OK;
}

// Address: 0x00165D00
// Status: matching
HRESULT __stdcall CInputTracker::GetDoublePressTime(DWORD * doublePressTime) {
	if (doublePressTime != NULL) {
		*doublePressTime = this->doublePressTime;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x00165D30
// Status: matching
// QueryInterface as CDeviceObject's, with this class's interface id.
HRESULT __stdcall CInputTracker::QueryInterface(const IID * riid, void * * ppvObject) {
	HRESULT hr;
	if (SameIID(riid, &IID_IUnknown) || SameIID(riid, &IID_CInputTracker)) {
		*ppvObject = this;
		this->AddRef();
		hr = S_OK;
	} else if (this->owner != NULL) {
		hr = this->owner->QueryInterface(*riid, ppvObject);
	} else {
		*ppvObject = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x00165DC0
// Status: matching
CInputTracker::CInputTracker(IUnknown * owner)
 : owner(owner), refCnt(1), device(NULL), devType(0), dataSize(0), countersSize(0), idleFrames(0), doublePressTime(0x14) {
	if (owner != NULL) {
		owner->AddRef();
	}
	memset(&this->state, 0, sizeof(this->state));
	memset(this->held, 0, sizeof(this->held));
	memset(this->doublePress, 0, sizeof(this->doublePress));
	memset(&this->caps, 0, sizeof(this->caps));
	_InterlockedIncrement(&g_inputObjectCount);
}

// Address: 0x00165E50
// Status: matching
// The scalar deleting destructor, with this destructor expanded in it: the object is compiled
// with /Ob2, as /O2 gives, and the destructor's own copy, which nothing calls, is left out by the
// linker. It waits for the destructor behind the constructor and so comes out last.
CInputTracker::~CInputTracker() {
	if (owner != NULL) {
		owner->Release();
		owner = NULL;
	}
	_InterlockedDecrement(&g_inputObjectCount);
}

extern const IID IID_CInputTracker;
