/* JSRF Decompilation: MUSASHI/SoundSystemFactory.hpp
The sound system of the library: CMGameSound8 has the IDirectSound and the managers, and a CSoundManager has sounds
(ISoundObject), by index and in groups.
*/

#ifndef SOUNDSYSTEMFACTORY_HPP
#define SOUNDSYSTEMFACTORY_HPP

#include <string.h>
#include "ClassFactory.hpp"
#include <xtl.h>
#include "ISoundObject.hpp"

struct CSoundManager;
struct SoundSetup;

#include "SoundCreationEntry.hpp"

extern const IID g_soundManagerIid;

// What a manager makes its sounds from
struct SoundSetup {
	DWORD size;
	UINT  count;
	SoundCreationEntry * entries;
};

// A function with an int index does it for every sound but the first when the index is -1.
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

DWORD * __cdecl CopyPointers(DWORD * from, DWORD * to, DWORD * dest);

typedef std::vector<ISoundObject *> SoundObjectVector;
typedef std::vector<SoundObjectVector> SoundGroupList;

struct CSoundManager {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall InitSounds(LPDIRECTSOUND directSound, SoundSetup * setup);
	virtual HRESULT __stdcall UpdatePlayback();
	virtual HRESULT __stdcall CreateSound(SoundCreationEntry * desc);
	virtual HRESULT __stdcall EnterSound(UINT index, ISoundObject * sound);
	virtual HRESULT __stdcall GetSound(UINT index, ISoundObject * * out);
	virtual HRESULT __stdcall RemoveSound(ISoundObject * item);
	virtual HRESULT __stdcall MakeCopy(ISoundObject * item, ISoundObject * * out);
	virtual HRESULT __stdcall AddSoundToGroup(UINT group, ISoundObject * sound);
	virtual HRESULT __stdcall RemoveSoundFromGroups(ISoundObject * sound);
	virtual HRESULT __stdcall FillParams(DWORD index, SoundParameters * params);
	virtual HRESULT __stdcall ApplyParams(int index, const SoundParameters * params);
	virtual HRESULT __stdcall GetStateFlags(DWORD index, DWORD * flags);
	virtual HRESULT __stdcall StartPlaying(int index, DWORD flags);
	virtual HRESULT __stdcall StopPlayback(int index, DWORD flags);
	virtual HRESULT __stdcall SetPlayPosition(int index, int ms, int origin);
	virtual HRESULT __stdcall SetVolumeRange(int index, int minVolume, int maxVolume);
	virtual HRESULT __stdcall CreateNotifiedBuffer(int index);
	virtual HRESULT __stdcall Reset(int index);
	virtual HRESULT __stdcall SetFormat(int index, const WAVEFORMATEX * format);
	virtual HRESULT __stdcall GetFormat(DWORD index, WAVEFORMATEX * * format);
	virtual HRESULT __stdcall CallNotImplemented(int index, DWORD value);
	virtual HRESULT __stdcall SetPaused(int index, DWORD paused);
	virtual HRESULT __stdcall GetPlayPosition(DWORD index, LONGLONG * position, DWORD flags);
	virtual HRESULT __stdcall ApplyParamsToGroup(UINT group, const SoundParameters * params);
	virtual HRESULT __stdcall AddBlock(DWORD index, const SoundDesc * desc);
	virtual HRESULT __stdcall AddQueueEntry(DWORD index, int offset, DWORD flags);
	virtual HRESULT __stdcall StartQueueEntry(DWORD index, DWORD flags);
	virtual HRESULT __stdcall GetNextBlockIndex(DWORD index, UINT * block);
	virtual HRESULT __stdcall SetNextBlock(DWORD index, UINT block);
	virtual HRESULT __stdcall SetNotifyDescription(DWORD index, const NotifyDescription * description);
	virtual HRESULT __stdcall GetNotifyDescription(DWORD index, NotifyDescription * description);
	virtual HRESULT __stdcall GetLength(DWORD index, LONGLONG * length, DWORD flags);
	virtual ~CSoundManager();

	CSoundManager(IUnknown * outer);

	IUnknown * outer;                 // 0x04
	ULONG refCnt;                     // 0x08
	LPDIRECTSOUND directSound;        // 0x0C
	SoundObjectVector sounds;           // 0x10
	SoundGroupList groups;       // 0x20
};

extern const IID CLSID_MGameSound8;

HRESULT __stdcall CreateSoundSystem(DWORD window, IUnknown * * out, IUnknown * outer);
extern LONG g_libraryObjectCount;     // the objects of the sound library alive

void * __cdecl operator new[](size_t);
void __cdecl operator delete[](void *);

struct CMGameSound8;

typedef std::vector<CSoundManager *> SoundManagerVector;

#include "ISoundSystem.hpp"

#include "ISoundDirectSound.hpp"

// AddRef and Release of both interfaces and the outer object, apart from the class for the order of the adjustor thunks
// (CMGameSound8.cpp). The count is the class's.
struct __declspec(novtable) CMGameSound8Base : public ISoundSystem, public ISoundDirectSound {
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();

	CMGameSound8Base(IUnknown * outer);

	IUnknown * outer;                 // 0x08
};

struct CMGameSound8 : public CMGameSound8Base {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * out);
	virtual HRESULT __stdcall CreateDirectSound(DWORD window);
	virtual HRESULT __stdcall CreateManager(UINT index, void * setup, CSoundManager * * out);
	virtual HRESULT __stdcall GetManager(UINT index, CSoundManager * * out);
	virtual HRESULT __stdcall RemoveManager(int index);
	virtual HRESULT __stdcall UpdateManagers();
	virtual HRESULT __stdcall GetCaps(DSCAPS * caps);
	virtual HRESULT __stdcall GetSpeakerConfig(DWORD * config);
	virtual HRESULT __stdcall NotImplemented(DWORD value) { return E_NOTIMPL; }
	virtual HRESULT __stdcall FillSoundParams(UINT index, UINT sound, SoundParameters * params);
	virtual HRESULT __stdcall ApplySoundParams(UINT index, UINT sound, const SoundParameters * params);
	virtual HRESULT __stdcall GetSoundState(UINT index, UINT sound, DWORD * flags);
	virtual HRESULT __stdcall StartSound(UINT index, UINT sound, DWORD flags);
	virtual HRESULT __stdcall StopSoundItem(UINT index, UINT sound, DWORD flags);
	virtual HRESULT __stdcall SetSoundPlayPosition(UINT index, UINT sound, int ms, int origin);
	virtual HRESULT __stdcall SetSoundVolumeRange(UINT index, UINT sound, int minVolume, int maxVolume);
	virtual HRESULT __stdcall CreateNotifiedSoundBuffer(UINT index, UINT sound);
	virtual HRESULT __stdcall ResetSound(UINT index, UINT sound);
	virtual HRESULT __stdcall SetSoundFormat(UINT index, UINT sound, const WAVEFORMATEX * format);
	virtual HRESULT __stdcall GetSoundFormat(UINT index, UINT sound, WAVEFORMATEX * * format);
	virtual HRESULT __stdcall ForwardNotImplemented(UINT index, UINT sound, DWORD value);
	virtual HRESULT __stdcall PauseSound(UINT index, UINT sound, DWORD paused);
	virtual HRESULT __stdcall GetSoundPlayPosition(UINT index, UINT sound, LONGLONG * position, DWORD flags);
	virtual HRESULT __stdcall ApplyGroupParams(UINT index, UINT group, const SoundParameters * params);
	virtual HRESULT __stdcall AddSoundBlock(UINT index, UINT sound, const SoundDesc * desc);
	virtual HRESULT __stdcall AddSoundQueueEntry(UINT index, UINT sound, int offset, DWORD flags);
	virtual HRESULT __stdcall StartSoundQueueEntry(UINT index, UINT sound, DWORD flags);
	virtual HRESULT __stdcall GetSoundNextBlockIndex(UINT index, UINT sound, UINT * block);
	virtual HRESULT __stdcall SetSoundNextBlock(UINT index, UINT sound, UINT block);
	virtual HRESULT __stdcall SetSoundNotifyDescription(UINT index, UINT sound, const NotifyDescription * description);
	virtual HRESULT __stdcall GetSoundNotifyDescription(UINT index, UINT sound, NotifyDescription * description);
	virtual HRESULT __stdcall GetSoundLength(UINT index, UINT sound, LONGLONG * length, DWORD flags);
	virtual HRESULT __stdcall CopySoundItem(UINT managerIndex, UINT itemIndex, UINT targetIndex);
	virtual HRESULT __stdcall QueryDirectSound(REFIID riid, void * * out);
	virtual ~CMGameSound8();

	CMGameSound8(IUnknown * outer);

	ULONG refCnt;                     // 0x0C
	DWORD window;                     // 0x10 that DirectSound cooperates with
	LPDIRECTSOUND directSound;        // 0x14
	DWORD audioFlags;                 // 0x18 XGetAudioFlags
	SoundManagerVector managers;       // 0x1C
};

#endif
