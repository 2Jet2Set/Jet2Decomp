/* JSRF Decompilation: MUSASHI/CInputTracker.hpp
The tracker of a device (InputDeviceClasses.hpp): it takes the device's state each frame and counts, for each key,
button and axis, the frames it has been held.
*/

#ifndef CINPUTTRACKER_HPP
#define CINPUTTRACKER_HPP

#include "ClassFactory.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

extern const IID IID_CInputTracker;
extern LONG g_inputObjectCount;          // the objects of the input library alive

// The size of the counters of a device type.
HRESULT __stdcall GetCountersSize(DWORD type, DWORD * size);

#include "InputDeviceClasses.hpp"

#endif
