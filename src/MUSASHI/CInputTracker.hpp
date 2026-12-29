/* JSRF Decompilation: MUSASHI/CInputTracker.hpp
Declarations for CInputTracker.cpp (MUSASHI, 0x00165570-0x00165E8E): the input state tracker
CInputTracker (vtable 0x001E2008) that a device of the input wrapper (CInputDevice) creates for
itself (the device's +0x20). It copies the device state (keyboard, mouse or joystick, by the
device type) each frame and keeps, per key, button and axis, how many frames it has been held
(counted up from 1, the negative of the count in the frame after release, 0 when idle) and the
frames since the press, up to the double press time, negated by a second press.

The class is in InputDeviceClasses.hpp, which the device includes.
*/

#ifndef CINPUTTRACKER_HPP
#define CINPUTTRACKER_HPP

#include "ClassFactory.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

extern const IID IID_CInputTracker;     // the interface id of CInputTracker
extern LONG g_inputObjectCount;          // the number of device objects alive

// The size of the counters of a device type (GetCountersSize).
HRESULT __stdcall GetCountersSize(DWORD type, DWORD * size);

#include "InputDeviceClasses.hpp"

#endif
