/* JSRF Decompilation: MUSASHI/DirectInputWrapper.hpp
What the classes of the input library share. The library sits on DirectInput 8 and has a manager (CMGameInput8), devices
(CInputDevice) and controllers (CController), which put the items of one or more devices together.
*/

#ifndef DIRECTINPUTWRAPPER_HPP
#define DIRECTINPUTWRAPPER_HPP

#include <string.h>
#include <stdlib.h>
#include <stddef.h>

#include <vector>
#include <string>
#include <stdexcept>
#include <xtl.h>

// As declared by <new>: the deallocation function does not throw.
void __cdecl operator delete(void *) throw();

#include "dinput.h"
#include "SameIID.h"

struct CMGameInput8;
struct CInputDevice;

// Where an axis or button of a device is in its state
struct StateMapping {
	DWORD size;
	DWORD count;
	const DWORD * offsets;
};

struct DeviceDescription {
	DWORD                dwSize;      // 0x000
	DIDEVICEINSTANCE instance;    // 0x004
	DIDEVCAPS        caps;        // 0x248
	DIDATAFORMAT     format;      // 0x274
};

struct CInputDevice;
struct CController;
struct CMGameInput8;
typedef CInputDevice * DevicePtr;

HRESULT __stdcall CreateInputDevice(CMGameInput8 * con, REFGUID instance, CInputDevice * * device, IUnknown * outer);
HRESULT __stdcall ReadDevices(CMGameInput8 * con, UINT * count);
HRESULT __stdcall UpdateControllers(CMGameInput8 * con, UINT * count);

BOOL __stdcall AppendDeviceInstance(DIDEVICEINSTANCE * instance, std::vector<DIDEVICEINSTANCE> * list);

struct CMGameInput8;
struct CInputDevice;

// The controllers that the game wants
struct ControllerInit;
struct ControllerSetup {
	DWORD size;      // 0x00
	UINT  count;     // 0x04
	ControllerInit * entries;  // 0x08
};

#include "CMGameInput8.hpp"


extern const DIDATAFORMAT g_joystickDataFormat;
extern const StateMapping g_joystickStateMapping;
extern LONG g_inputObjectCount;                      // the objects of the input library alive

extern DWORD g_mouseAxisOffsets[3];
extern DWORD g_joystickAxisOffsets[6];

// An effect that CreateEffectFromDesc makes, with the parameters of its function
enum {
	FORCE_EFFECT_RAMP = 1,
	FORCE_EFFECT_CONSTANT = 2,
	FORCE_EFFECT_SPRING = 3,
	FORCE_EFFECT_SAWTOOTH = 4,
	FORCE_EFFECT_TRIANGLE = 5,
};
struct ForceEffectDescription {
	DWORD type;
	DWORD params[6];
};

struct CInputTracker;

union DeviceState {
	BYTE          keys[256];           // 0x80 when down
	DIMOUSESTATE2 mouse;
	DIJOYSTATE    joystick;
};

#include "CInputDevice.hpp"

#endif
