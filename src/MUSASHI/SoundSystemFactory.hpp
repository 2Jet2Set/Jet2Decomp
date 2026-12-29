/* JSRF Decompilation: MUSASHI/SoundSystemFactory.hpp
Declarations for SoundSystemFactory.cpp (MUSASHI, 0x00167E70-0x0016B71F): the class factory and
the sound system of the library. CMGameSound8 (vtable 0x001E3A70, second vtable 0x001E3A5C at +4) owns a vector of
sound managers, and creates them (slot 4) and forwards its slots to them; the manager
ISoundSystem (vtable 0x001E3B00, 36 slots) of a DirectSound is the second half of the file.

The objects are COM style: the methods are __stdcall members (the object is the first
stack argument). The factory, the sound system (two bases, two vtables) and the manager are
classes with virtual functions in slot order, so the compiler emits their vtables and the
adjustor thunks of the sound system's second vtable.
The manager: +0x0C holds the IDirectSound it was initialized with (0 before). +0x10 is a vector of the
sound objects; most methods take the index of one of them (slot 7 hands it out with a
reference) and forward the call to its vtable, or, for the index -1, to every object but the
first. +0x20 is a vector of groups, each a vector of sound objects (slot 0x68 steps through
one group).
*/

#ifndef SOUNDSYSTEMFACTORY_HPP
#define SOUNDSYSTEMFACTORY_HPP

#include <string.h>
#include "ClassFactory.hpp"
#include <xtl.h>
#include "ISoundObject.hpp"

struct CSoundManager;
struct SoundSetup;

// The description of a sound object handed to the manager's slot 5
#include "SoundCreationEntry.hpp"

// The description InitSounds is initialized with: its size (0xC), the number of entries and
// the entries (0x38 bytes each).
extern const IID g_soundManagerIid;

struct SoundSetup {
	DWORD size;
	UINT  count;
	SoundCreationEntry * entries;
};

// The sound manager (vtable 0x001E3B00, 36 slots). The class has virtual functions in slot order,
// so the compiler emits the vtable as data with its relocations (verified at 0x001E3B00). The two
// Dinkumware vectors of the manager are instances local to this object: the vector of sound
// objects (+0x10, 4 byte elements) and the vector of groups (+0x20, 16 byte elements, each a
// vector of sound objects). Their helpers are the code between the manager's slots.
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

// The shared copy of a range of pointers (std::copy), and the thiscall adapters of the
// uninitialized copy of the previous object's vectors.
DWORD * __cdecl CopyPointers(DWORD * from, DWORD * to, DWORD * dest);

typedef std::vector<ISoundObject *> SoundObjectVector;
typedef std::vector<SoundObjectVector> SoundGroupList;

struct CSoundManager {
	// IUnknown
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);      // 0x00169D50 QueryInterface
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }   // shared body 0x00177FE0
	virtual ULONG __stdcall Release();                                           // 0x00169550 Release
	virtual HRESULT __stdcall InitSounds(LPDIRECTSOUND directSound, SoundSetup * setup);   // slot 3
	virtual HRESULT __stdcall UpdatePlayback();                                         // slot 4
	virtual HRESULT __stdcall CreateSound(SoundCreationEntry * desc);                     // slot 5
	virtual HRESULT __stdcall EnterSound(UINT index, ISoundObject * sound);            // slot 6: enters a sound object
	virtual HRESULT __stdcall GetSound(UINT index, ISoundObject * * out);        // slot 7
	virtual HRESULT __stdcall RemoveSound(ISoundObject * item);                     // slot 8
	virtual HRESULT __stdcall MakeCopy(ISoundObject * item, ISoundObject * * out);      // slot 9
	virtual HRESULT __stdcall AddSoundToGroup(UINT group, ISoundObject * sound);            // slot 10: enters a sound object into a group
	virtual HRESULT __stdcall RemoveSoundFromGroups(ISoundObject * sound);                        // slot 11: removes it from the groups
	virtual HRESULT __stdcall FillParams(DWORD index, SoundParameters * params);               // slot 12
	virtual HRESULT __stdcall ApplyParams(int index, const SoundParameters * params);                 // slot 13
	virtual HRESULT __stdcall GetStateFlags(DWORD index, DWORD * flags);               // slot 14
	virtual HRESULT __stdcall StartPlaying(int index, DWORD flags);                 // slot 15
	virtual HRESULT __stdcall StopPlayback(int index, DWORD flags);                 // slot 16
	virtual HRESULT __stdcall SetPlayPosition(int index, int ms, int origin); // slot 17
	virtual HRESULT __stdcall SetVolumeRange(int index, int minVolume, int maxVolume);  // slot 18
	virtual HRESULT __stdcall CreateNotifiedBuffer(int index);                       // slot 19
	virtual HRESULT __stdcall Reset(int index);                                // slot 20
	virtual HRESULT __stdcall SetFormat(int index, const WAVEFORMATEX * format);                 // slot 21
	virtual HRESULT __stdcall GetFormat(DWORD index, WAVEFORMATEX * * format);               // slot 22
	virtual HRESULT __stdcall CallNotImplemented(int index, DWORD value);                       // slot 23
	virtual HRESULT __stdcall SetPaused(int index, DWORD paused);                 // slot 24
	virtual HRESULT __stdcall GetPlayPosition(DWORD index, LONGLONG * position, DWORD flags); // slot 25
	virtual HRESULT __stdcall ApplyParamsToGroup(UINT group, const SoundParameters * params);                // slot 26
	virtual HRESULT __stdcall AddBlock(DWORD index, const SoundDesc * desc);   // slot 27
	virtual HRESULT __stdcall AddQueueEntry(DWORD index, int offset, DWORD flags);   // slot 28
	virtual HRESULT __stdcall StartQueueEntry(DWORD index, DWORD flags);               // slot 29
	virtual HRESULT __stdcall GetNextBlockIndex(DWORD index, UINT * block);             // slot 30
	virtual HRESULT __stdcall SetNextBlock(DWORD index, UINT block);                  // slot 31
	virtual HRESULT __stdcall SetNotifyDescription(DWORD index, const NotifyDescription * description);               // slot 32
	virtual HRESULT __stdcall GetNotifyDescription(DWORD index, NotifyDescription * description);               // slot 33
	virtual HRESULT __stdcall GetLength(DWORD index, LONGLONG * length, DWORD flags);   // slot 34
	virtual ~CSoundManager();                                                          // slot 35: 0x0016B180 with the scalar deleting destructor 0x0016B5C0

	CSoundManager(IUnknown * outer);                                                   // 0x0016B100

	IUnknown * outer;                 // 0x04 the aggregating object it was created from
	ULONG refCnt;                     // 0x08
	LPDIRECTSOUND directSound;        // 0x0C
	SoundObjectVector sounds;           // 0x10
	SoundGroupList groups;       // 0x20
};

extern const IID g_iidSoundDirectSound;
extern const IID g_iidSoundSystem;
extern const IID CLSID_MGameSound8;
extern const IID g_directSound8;

HRESULT __stdcall NewSoundSystem(IUnknown * outer, IUnknown * * out);
HRESULT __stdcall GetSoundClassObject(const IID * clsid, const IID * riid, void * * out);
HRESULT __stdcall CreateSoundInstance(const IID * clsid, IUnknown * outer, DWORD context, const IID * riid, void * * out);
HRESULT __stdcall CreateSoundSystem(DWORD window, IUnknown * * out, IUnknown * outer);
extern LONG g_soundLockCount;       // the number of locks of the class factory
extern LONG g_libraryObjectCount;     // the number of the library's objects alive (each object counts itself)

void * __cdecl operator new[](size_t);
void __cdecl operator delete[](void *);

struct CMGameSound8;

// The factory of the sound system (vtable 0x001E38E4: QueryInterface 0x00179350, AddRef
// 0x00177FE0, Release 0x001664D0, CreateInstance 0x00167E90, LockServer 0x00167FA0, scalar
// deleting destructor 0x00167E70). Virtual functions in slot order, so the compiler emits the
// vtable as data with its relocations. QueryInterface and AddRef are shared library bodies
// (QueryInterface only declared); Release is the one body of
// every class factory (0x001664D0, claimed in CDirectInput8Factory.cpp), defined here inline as the
// same code. The scalar deleting destructor is generated (the destructor has nothing to do).
struct CMGameSound8Factory {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x00179350, not defined here
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall CreateInstance(IUnknown * outer, const IID * riid, void * * out);   // 0x00167E90 CreateInstance
	virtual HRESULT __stdcall LockServer(BOOL lock);                              // 0x00167FA0 LockServer
	virtual ~CMGameSound8Factory();                                                  // 0x00167E70 scalar deleting destructor

	CMGameSound8Factory();

	DWORD reserved;         // 0x04, zero, never read
	ULONG refCnt;         // 0x08
};

// The vector of the sound managers of CMGameSound8 (Dinkumware's std::vector with an empty
// allocator at +0); this instance has its own _Xlen, _Insert_n and resize in this object.
typedef std::vector<CSoundManager *> SoundManagerVector;

int __stdcall LoadEffectsImage(DWORD * soundSystem, char * fpath, UINT * location);

// The sound system is a COM style class with two bases, both pure interfaces without data: the
// interface of 36 slots (vtable 0x001E3A70, the primary base at +0) and a second interface of
// four slots (vtable 0x001E3A5C at +4) that hands out the IDirectSound. The class overrides the
// IUnknown slots of both, so the compiler makes the adjustor thunks of the second vtable
// (0x00168FF0 AddRef, 0x00169000 Release, 0x00169010 QueryInterface) and stores both vtables in
// the constructor and the destructor. The IUnknown slots carry the names of the
// class's bodies (QueryInterface 0x00168310, Release 0x00168230) so that one function
// overrides the slot in both interfaces; AddRef is the shared library body 0x00174C20,
// defined in the class as the same code (as CMemStream of CMemStream does).
#include "ISoundSystem.hpp"

#include "ISoundDirectSound.hpp"

// The two IUnknown slots of both interfaces and the outer object, which its constructor stores
// ahead of the class's vtables. It has no vtable of its own; the count the two slots work on is
// the class's. Its adjustor thunks are a group apart from the class's (CMGameSound8.cpp).
struct __declspec(novtable) CMGameSound8Base : public ISoundSystem, public ISoundDirectSound {
	virtual ULONG   __stdcall AddRef();                                             // shared body 0x00174C20
	virtual ULONG   __stdcall Release();                                       // 0x00168230 slot 2 Release

	CMGameSound8Base(IUnknown * outer);

	IUnknown * outer;                 // 0x08 the object it was created from (AddRef'ed)
};

struct CMGameSound8 : public CMGameSound8Base {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * out);         // 0x00168310 slot 0
	virtual HRESULT __stdcall CreateDirectSound(DWORD window);                          // 0x00168480 slot 3
	virtual HRESULT __stdcall CreateManager(UINT index, void * setup, CSoundManager * * out);    // 0x00169460 slot 4
	virtual HRESULT __stdcall GetManager(UINT index, CSoundManager * * out);       // 0x00168AF0 slot 5
	virtual HRESULT __stdcall RemoveManager(int index);                              // 0x00168EC0 slot 6
	virtual HRESULT __stdcall UpdateManagers();                                       // 0x00168550 slot 7
	virtual HRESULT __stdcall GetCaps(DSCAPS * caps);                          // 0x00168500 slot 8
	virtual HRESULT __stdcall GetSpeakerConfig(DWORD * config);                         // 0x001684E0 slot 9
	// slot 10: E_NOTIMPL, the body 0x001504B0 of MGameGL.cpp (folded), written here as the same code
	virtual HRESULT __stdcall NotImplemented(DWORD value) { return 0x80004001; }
	virtual HRESULT __stdcall FillSoundParams(UINT index, UINT sound, SoundParameters * params);   // 0x001685B0 forwards to slot 0x30
	virtual HRESULT __stdcall ApplySoundParams(UINT index, UINT sound, const SoundParameters * params);   // 0x00168610 forwards to slot 0x34
	virtual HRESULT __stdcall GetSoundState(UINT index, UINT sound, DWORD * flags);   // 0x00168670 forwards to slot 0x38
	virtual HRESULT __stdcall StartSound(UINT index, UINT sound, DWORD flags);   // 0x001686D0 forwards to slot 0x3C
	virtual HRESULT __stdcall StopSoundItem(UINT index, UINT sound, DWORD flags);   // 0x00168730 forwards to slot 0x40
	virtual HRESULT __stdcall SetSoundPlayPosition(UINT index, UINT sound, int ms, int origin); // 0x00168790 forwards to slot 0x44
	virtual HRESULT __stdcall SetSoundVolumeRange(UINT index, UINT sound, int minVolume, int maxVolume);   // 0x00168850 forwards to slot 0x48
	virtual HRESULT __stdcall CreateNotifiedSoundBuffer(UINT index, UINT sound); // 0x001688B0 forwards to slot 0x4C
	virtual HRESULT __stdcall ResetSound(UINT index, UINT sound);   // 0x00168910 forwards to slot 0x50
	virtual HRESULT __stdcall SetSoundFormat(UINT index, UINT sound, const WAVEFORMATEX * format);   // 0x00168970 forwards to slot 0x54
	virtual HRESULT __stdcall GetSoundFormat(UINT index, UINT sound, WAVEFORMATEX * * format);   // 0x001689D0 forwards to slot 0x58
	virtual HRESULT __stdcall ForwardNotImplemented(UINT index, UINT sound, DWORD value);         // 0x00168A30 forwards to slot 0x5C
	virtual HRESULT __stdcall PauseSound(UINT index, UINT sound, DWORD paused);   // 0x00168A90 forwards to slot 0x60
	virtual HRESULT __stdcall GetSoundPlayPosition(UINT index, UINT sound, LONGLONG * position, DWORD flags); // 0x001687F0 slot 24, forwards to slot 0x64
	virtual HRESULT __stdcall ApplyGroupParams(UINT index, UINT group, const SoundParameters * params);   // 0x00168B60 forwards to slot 0x68
	virtual HRESULT __stdcall AddSoundBlock(UINT index, UINT sound, const SoundDesc * desc);   // 0x00168BC0 forwards to slot 0x6C
	virtual HRESULT __stdcall AddSoundQueueEntry(UINT index, UINT sound, int offset, DWORD flags);   // 0x00168C20 forwards to slot 0x70
	virtual HRESULT __stdcall StartSoundQueueEntry(UINT index, UINT sound, DWORD flags);   // 0x00168C80 forwards to slot 0x74
	virtual HRESULT __stdcall GetSoundNextBlockIndex(UINT index, UINT sound, UINT * block); // 0x00168CE0 forwards to slot 0x78
	virtual HRESULT __stdcall SetSoundNextBlock(UINT index, UINT sound, UINT block);      // 0x00168D40 forwards to slot 0x7C
	virtual HRESULT __stdcall SetSoundNotifyDescription(UINT index, UINT sound, const NotifyDescription * description);   // 0x00168DA0 forwards to slot 0x80
	virtual HRESULT __stdcall GetSoundNotifyDescription(UINT index, UINT sound, NotifyDescription * description);   // 0x00168E00 forwards to slot 0x84
	virtual HRESULT __stdcall GetSoundLength(UINT index, UINT sound, LONGLONG * length, DWORD flags);   // 0x00168E60 forwards to slot 0x88
	virtual HRESULT __stdcall CopySoundItem(UINT managerIndex, UINT itemIndex, UINT targetIndex);   // 0x00168260 slot 34
	virtual HRESULT __stdcall QueryDirectSound(const IID * riid, void * * out);     // 0x00168400, ISoundDirectSound's slot 3
	virtual ~CMGameSound8();                                                // 0x00168F60, slot 35: scalar deleting destructor 0x001690A0

	CMGameSound8(IUnknown * outer);                                         // 0x001693E0

	ULONG refCnt;                     // 0x0C
	DWORD window;                     // 0x10 the window of the cooperative level
	LPDIRECTSOUND directSound;        // 0x14
	DWORD audioFlags;                 // 0x18 XGetAudioFlags
	SoundManagerVector managers;       // 0x1C
};

#endif
