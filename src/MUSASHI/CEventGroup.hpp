/* JSRF Decompilation: MUSASHI/CEventGroup.hpp
An event that has others below it: they can be set, reset and waited for together (MakeEventGroup makes one).
*/

#ifndef CEVENTGROUP_HPP
#define CEVENTGROUP_HPP

#include "Event.hpp"

extern const IID IID_CEventGroup;

struct CEventGroup;

struct CEventGroup {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall MakeEvent(void * attributes, BOOL manualReset, BOOL initialState, const char * eventName);
	virtual HRESULT __stdcall GetEvent(HANDLE * out);
	virtual HRESULT __stdcall Wait(DWORD milliseconds, DWORD * which);
	virtual HRESULT __stdcall SetEventTree(DWORD recurse);
	virtual HRESULT __stdcall ResetEventTree(DWORD recurse);
	virtual HRESULT __stdcall AddChild(CEventGroup * child);
	virtual HRESULT __stdcall GetChild(const char * name, UINT index, CEventGroup * * out);
	virtual HRESULT __stdcall RemoveChild(CEventGroup * child);
	virtual HRESULT __stdcall GetName(char * buffer, UINT size);
	virtual ~CEventGroup();

	CEventGroup(IUnknown * outer);
	void CollectHandles(std::vector<void *> * handles);

	IUnknown * outer;                // 0x04
	ULONG refCnt;                    // 0x08
	HANDLE event;                    // 0x0C
	std::vector<CEventGroup *> children;    // 0x10
	std::string name;                // 0x20
};

// Makes a group with its event; outer is the object that holds it, or NULL.
extern "C" HRESULT __stdcall MakeEventGroup(void * attributes, BOOL manualReset, BOOL initialState, const char * eventName,
		CEventGroup * * out, IUnknown * outer);

#endif
