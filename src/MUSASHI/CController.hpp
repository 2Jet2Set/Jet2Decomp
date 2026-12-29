/* JSRF Decompilation: MUSASHI/CController.hpp
A set of controllers (Controller.cpp): it combines the devices of the input library into the inputs a caller asks for
(ControllerItemTypes.hpp) and gives each controller's state. */

#ifndef CCONTROLLER_HPP
#define CCONTROLLER_HPP

#include "Controller.hpp"

#pragma intrinsic(_InterlockedIncrement)

struct ControllerInit;

struct CController {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall Configure(IUnknown * source, ControllerInit * init);
	virtual HRESULT __stdcall AddDevice(CInputDevice * device);
	virtual HRESULT __stdcall GetDevice(DWORD key, UINT kindAndIndex, CInputDevice * * out);
	virtual HRESULT __stdcall RemoveDevice(CInputDevice * device);
	virtual HRESULT __stdcall CreateItem(ControllerItemDescription * entry, IUnknown ** out);
	virtual HRESULT __stdcall AddItem(CControllerItem * item);
	virtual HRESULT __stdcall GetItem(int controller, UINT index, CControllerItem * * out);
	virtual HRESULT __stdcall RemoveItem(CControllerItem * item);
	virtual HRESULT __stdcall UpdateItems();
	virtual HRESULT __stdcall SetControllerParameters(int controller, const ControllerItemParameters * param);
	virtual HRESULT __stdcall GetControllerParameters(int controller, ControllerItemParameters * param);
	virtual HRESULT __stdcall GetControllerStates(ControllerRequest * request);
	virtual HRESULT __stdcall CreateItems(UINT count, ControllerItemDescription * entries, UINT * done);
	virtual HRESULT __stdcall GetItemDescriptions(UINT count, ControllerItemDescription * entries, UINT * done);
	// The scalar deleting destructor, written out
	virtual CController * Destroy(BYTE flags);

	IUnknown *      owner;              // 0x004 the outer object
	ULONG           refCnt;             // 0x008
	DWORD           manager;        // 0x00C set by Configure, 0 before
	BYTE            name[MAX_PATH];        // 0x010
	int             controllerCount;    // 0x114
	DeviceVector devices;           // 0x118
	ItemList    items;              // 0x128
	RecordVector records;           // 0x134 the last state of each controller

	CController(IUnknown * owner);
	~CController();
	HRESULT __stdcall FindDeviceByName(char * name, BYTE index, CInputDevice * * out);
	HRESULT __stdcall FindDeviceByProductId(REFGUID guid, BYTE index, CInputDevice * * out);
	HRESULT __stdcall FindDeviceByType(UINT type, BYTE index, CInputDevice * * out);
	HRESULT __stdcall GetControllerState(int controller, ControllerRecord * out, DWORD flags);
};

#endif
