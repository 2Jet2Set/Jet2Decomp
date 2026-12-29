/* JSRF Decompilation: MUSASHI/DirectInputWrapper.hpp
The input library of MUSASHI, what its objects share: the records the devices hand out and the vectors they are kept in.
It sits on DirectInput 8 (dinput.h) and gives its devices interfaces of its own (InputInterfaces.hpp), COM objects whose
methods are __stdcall members. The manager is CMGameInput8 (CMGameInput8.hpp), a device CInputDevice (CInputDevice.hpp).
*/

#ifndef DIRECTINPUTWRAPPER_HPP
#define DIRECTINPUTWRAPPER_HPP

#include <string.h>
#include <stdlib.h>
#include <stddef.h>

// Layout: stand-in (every user of std::_Construct comes out one pass later in the original than with <new>'s
// placement new, as if that body were listed behind the instances of the templates; as a template it is. In
// the five objects with vectors that are out of order this puts them in place, and it moves no other function.
// The original's source for it is not known; the code is the same.)
#define __PLACEMENT_NEW_INLINE
template<class T> inline void * __cdecl operator new(size_t, T * where) { return where; }
template<class T> inline void __cdecl operator delete(void *, T *) {}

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

// A device's state mapping: the size of the record, the number of offsets and the table of word offsets that
// PassStateToObjects reads.
struct StateMapping {
	DWORD size;
	DWORD count;
	const DWORD * offsets;
};

// The description of a device that the wrapper keeps and hands out (0x28C bytes): a size, the
// instance, the capabilities and the data format.
struct DeviceDescription {
	DWORD                dwSize;      // 0x28C
	DIDEVICEINSTANCE instance;    // 0x004
	DIDEVCAPS        caps;        // 0x248
	DIDATAFORMAT     format;      // 0x274
};

// The element types of the manager's vectors: the name stays the real one in the units that
// read this header with a view of the device class under the same name.
#ifndef DEVICEPTR_DEFINED
#define DEVICEPTR_DEFINED
struct CInputDevice;
typedef CInputDevice * DevicePtr;
#endif
struct CController;

// ---- the vectors ----

// The iterator of the vector: a class wrapping the pointer (Dinkumware's _Ptrit, derived from an
// empty base), passed by value through its copy constructor.
struct RandomAccessIterator {
};
template<class T> struct PtrIt : RandomAccessIterator {
	T * current;
	PtrIt() { }
	PtrIt(T * p) : current(p) { }
	PtrIt(const PtrIt & other) : current(other.current) { }
	T * base() const { return current; }
	PtrIt operator+(int n) const { return PtrIt(current + n); }
	PtrIt operator-(int n) const { return PtrIt(current - n); }
};

// The category tag of the pointer type: an empty class passed by value.
struct PtrCategory {
};
// std::_Uninitialized_copy of 4 byte elements (one library body for every such vector, defined in
// Thread.cpp). C++ linkage: under /GX VC7 treats an extern "C" callee as non-throwing and
// drops the try block of _Insert_n around it.
DWORD * __cdecl _Uninit_copy(PtrIt<DWORD> from, PtrIt<DWORD> to, DWORD * dest, void * alloc, PtrCategory category);
IUnknown ** __cdecl _Uninit_copy(PtrIt<IUnknown *> from, PtrIt<IUnknown *> to, IUnknown ** dest, void * alloc, PtrCategory category);

// Functions of the previous object
HRESULT __stdcall CreateInputDevice(CMGameInput8 * con, REFGUID instance, CInputDevice * * device, IUnknown * outer);
HRESULT __stdcall ReadDevices(CMGameInput8 * con, UINT * count);
HRESULT __stdcall UpdateControllers(CMGameInput8 * con, UINT * count);

extern "C" void __cdecl _Uninit_fill_n(void * dest, UINT count, const void * value, void * vector, PtrCategory category);

// ---- the manager ----

BOOL __stdcall AppendDeviceInstance(DIDEVICEINSTANCE * instance, std::vector<DIDEVICEINSTANCE> * list);   // 0x001618D0

struct CMGameInput8;
struct CInputDevice;

// A description of the controllers wanted: 0xC bytes, followed by the entries of 0x114 bytes.
struct ControllerInit;
struct ControllerSetup {
	DWORD size;      // 0x0C
	UINT  count;     // 0x04
	ControllerInit * entries;  // 0x08 count entries of 0x114 bytes
};

#include "CMGameInput8.hpp"

// ---- the device object (vtable 0x001E1968) ----

extern const DIDATAFORMAT g_joystickDataFormat;   // the data format of the joystick state
extern const StateMapping g_joystickStateMapping;       // a description (0xC, 0x50, table) copied to stateMapping
extern LONG g_inputObjectCount;                      // the number of device objects alive

extern DWORD g_mouseAxisOffsets[3];      // the offsets of the axes of a mouse
extern DWORD g_joystickAxisOffsets[6];      // the offsets of the axes of a joystick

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

// The object that the device creates for itself (its tracker, InputDeviceClasses.hpp)
struct CInputTracker;

// What CopyDeviceInfo hands out is copied from here.
union DeviceState {
	BYTE          keys[256];           // keyboard: one byte per key, 0x80 = down
	DIMOUSESTATE2 mouse;
	DIJOYSTATE    joystick;
};

#include "CInputDevice.hpp"

#endif
