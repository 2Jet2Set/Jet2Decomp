/* JSRF Decompilation: MUSASHI/ControllerItemTypes.hpp
An input of a controller of the input library and what the caller describes it with. A controller (CController) keeps
its items in a list. */

#ifndef CONTROLLERITEMTYPES_HPP
#define CONTROLLERITEMTYPES_HPP

#include "DirectInputWrapper.hpp"

#pragma intrinsic(_InterlockedIncrement)

// What an item is made from.
struct ControllerItemDescription {
	DWORD dwSize;           // 0x00
	int   controller;       // 0x04 the index of its controller
	DWORD repeatDelay;         // 0x08 the frames before the first repeat
	DWORD repeatInterval;         // 0x0C the frames between repeats, 0 none
	int   deadZone;         // 0x10 values up to this are 0
	int   limit;            // 0x14 values from this on are 10000
	DWORD objects[8];       // 0x18 what it reads (CInputDevice::GetObjectValue), 0 ends the list
	BYTE  userData[0x20];         // 0x38 handed out with the state
	DWORD userValue;               // 0x58
};

// The part of the description that can be changed later.
enum {
	ITEM_PARAMETER_REPEAT = 1,       // the times of the auto repeat
	ITEM_PARAMETER_DEAD_ZONE = 2,    // the dead zone and the limit
};
struct ControllerItemParameters {
	DWORD dwSize;
	DWORD dwFlags;          // which of them, ITEM_PARAMETER_*
	DWORD repeatDelay;
	DWORD repeatInterval;
	DWORD deadZone;
	DWORD limit;
};

struct ControllerItemState {
	int   value;            // the scaled value
	DWORD held;
	int   signal;
	DWORD doublePress;
	BYTE * userData;
	DWORD userValue;
};

struct __declspec(novtable) IControllerItem {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG __stdcall AddRef() = 0;
	virtual ULONG __stdcall Release() = 0;
	virtual HRESULT __stdcall SetDescription(const ControllerItemDescription * description) = 0;
	virtual HRESULT __stdcall SetParameters(const ControllerItemParameters * parameters) = 0;
	virtual HRESULT __stdcall GetParameters(ControllerItemParameters * parameters) = 0;
	virtual HRESULT __stdcall GetState(ControllerItemState * state) = 0;
	virtual HRESULT __stdcall GetDescription(ControllerItemDescription * description) = 0;
	virtual HRESULT __stdcall UpdateState(CInputDevice * device) = 0;
	virtual HRESULT __stdcall Clone(IUnknown * * out) = 0;
	virtual HRESULT __stdcall SetDoublePressTime(DWORD doublePressTime) = 0;
	virtual HRESULT __stdcall GetDoublePressTime(DWORD * doublePressTime) = 0;
};
extern const IID IID_IControllerItem;

struct CControllerItem : public IControllerItem {
	CControllerItem(IUnknown * owner);
	virtual ~CControllerItem();

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall SetDescription(const ControllerItemDescription * description);
	virtual HRESULT __stdcall SetParameters(const ControllerItemParameters * parameters);
	virtual HRESULT __stdcall GetParameters(ControllerItemParameters * parameters);
	virtual HRESULT __stdcall GetState(ControllerItemState * state);
	virtual HRESULT __stdcall GetDescription(ControllerItemDescription * description);
	virtual HRESULT __stdcall UpdateState(CInputDevice * device);
	virtual HRESULT __stdcall Clone(IUnknown * * out);
	virtual HRESULT __stdcall SetDoublePressTime(DWORD doublePressTime);
	virtual HRESULT __stdcall GetDoublePressTime(DWORD * doublePressTime);

	IUnknown * owner;                  // 0x04 the outer object
	ULONG refCnt;                      // 0x08
	int value;                         // 0x0C -10000 to 10000
	int held;                          // 0x10 the frames held, negative in the frame after the release
	int doublePress;                        // 0x14 the frames since the press, negative at a double press
	int doublePressTime;               // 0x18 the frames a double press may take
	int signal;                        // 0x1C 1 on a press and on a repeat, -1 on a release
	int raw;                           // 0x20 what the first object gives
	int rawLimit;                      // 0x24 its range
	DWORD reported;                    // 0x28 a bit for each object reported in this update
	UINT count;                        // 0x2C the objects it has
	ControllerItemDescription description;   // 0x30
};

// The controllers a caller wants: a group of items for each device.
struct ControllerGroup {
	DWORD unused_0x00;
	DWORD key;           // the device, as IInputManager::FindDevice takes it
	DWORD kindAndIndex;
	UINT  itemCount;
	ControllerItemDescription * items;
};
struct ControllerInit {
	DWORD dwSize;
	int   controllers;        // how many
	UINT  groupCount;
	ControllerGroup * groups;
	char  name[MAX_PATH];
};

#endif
