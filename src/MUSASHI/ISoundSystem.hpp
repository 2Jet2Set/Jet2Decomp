/* JSRF Decompilation: MUSASHI/ISoundSystem.hpp
The interface of the sound system, which CMGameSound8 implements and the game holds in g_soundSystem. The functions from
FillSoundParams on are those of a sound (CSoundManager); index is the manager's. */

#ifndef ISOUNDSYSTEM_HPP
#define ISOUNDSYSTEM_HPP

#include <xtl.h>

struct CSoundManager;
struct SoundDesc;
struct SoundParameters;
struct NotifyDescription;

// What GetSoundState and a sound's own GetStateFlags tell
enum {
	SOUND_STATE_PLAYING = 0x1,
	SOUND_STATE_REPEATS = 0x4,
	SOUND_STATE_HARDWARE_LOOP = 0x8,
	SOUND_STATE_PAUSED = 0x80000000
};

struct __declspec(novtable) ISoundSystem {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * out) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall CreateDirectSound(DWORD window) = 0;
	virtual HRESULT __stdcall CreateManager(UINT index, void * setup, CSoundManager * * out) = 0;
	virtual HRESULT __stdcall GetManager(UINT index, CSoundManager * * out) = 0;
	virtual HRESULT __stdcall RemoveManager(int index) = 0;
	virtual HRESULT __stdcall UpdateManagers() = 0;
	virtual HRESULT __stdcall GetCaps(DSCAPS * caps) = 0;
	virtual HRESULT __stdcall GetSpeakerConfig(DWORD * config) = 0;
	virtual HRESULT __stdcall NotImplemented(DWORD value) = 0;
	virtual HRESULT __stdcall FillSoundParams(UINT index, UINT sound, SoundParameters * params) = 0;
	virtual HRESULT __stdcall ApplySoundParams(UINT index, UINT sound, const SoundParameters * params) = 0;
	virtual HRESULT __stdcall GetSoundState(UINT index, UINT sound, DWORD * flags) = 0;
	virtual HRESULT __stdcall StartSound(UINT index, UINT sound, DWORD flags) = 0;
	virtual HRESULT __stdcall StopSoundItem(UINT index, UINT sound, DWORD flags) = 0;
	virtual HRESULT __stdcall SetSoundPlayPosition(UINT index, UINT sound, int ms, int origin) = 0;
	virtual HRESULT __stdcall SetSoundVolumeRange(UINT index, UINT sound, int minVolume, int maxVolume) = 0;
	virtual HRESULT __stdcall CreateNotifiedSoundBuffer(UINT index, UINT sound) = 0;
	virtual HRESULT __stdcall ResetSound(UINT index, UINT sound) = 0;
	virtual HRESULT __stdcall SetSoundFormat(UINT index, UINT sound, const WAVEFORMATEX * format) = 0;
	virtual HRESULT __stdcall GetSoundFormat(UINT index, UINT sound, WAVEFORMATEX * * format) = 0;
	virtual HRESULT __stdcall ForwardNotImplemented(UINT index, UINT sound, DWORD value) = 0;
	virtual HRESULT __stdcall PauseSound(UINT index, UINT sound, DWORD paused) = 0;
	virtual HRESULT __stdcall GetSoundPlayPosition(UINT index, UINT sound, LONGLONG * position, DWORD flags) = 0;
	virtual HRESULT __stdcall ApplyGroupParams(UINT index, UINT group, const SoundParameters * params) = 0;
	virtual HRESULT __stdcall AddSoundBlock(UINT index, UINT sound, const SoundDesc * desc) = 0;
	virtual HRESULT __stdcall AddSoundQueueEntry(UINT index, UINT sound, int offset, DWORD flags) = 0;
	virtual HRESULT __stdcall StartSoundQueueEntry(UINT index, UINT sound, DWORD flags) = 0;
	virtual HRESULT __stdcall GetSoundNextBlockIndex(UINT index, UINT sound, UINT * block) = 0;
	virtual HRESULT __stdcall SetSoundNextBlock(UINT index, UINT sound, UINT block) = 0;
	virtual HRESULT __stdcall SetSoundNotifyDescription(UINT index, UINT sound, const NotifyDescription * description) = 0;
	virtual HRESULT __stdcall GetSoundNotifyDescription(UINT index, UINT sound, NotifyDescription * description) = 0;
	virtual HRESULT __stdcall GetSoundLength(UINT index, UINT sound, LONGLONG * length, DWORD flags) = 0;
	virtual HRESULT __stdcall CopySoundItem(UINT managerIndex, UINT itemIndex, UINT targetIndex) = 0;
};
extern const IID IID_ISoundSystem;

HRESULT __stdcall LoadEffectsImage(ISoundSystem * soundSystem, const char * path, LPCDSEFFECTIMAGELOC location);

#endif
