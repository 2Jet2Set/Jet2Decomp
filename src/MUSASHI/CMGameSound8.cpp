/* JSRF Decompilation: MUSASHI/CMGameSound8.cpp
The sound system: it holds the IDirectSound and the managers of the sounds, and passes a call for a sound on to its
manager.

AddRef and Release are overridden in a base of their own that holds the outer object. In the class the adjustor thunks of
the second interface would come out in that interface's order, QueryInterface first; so there are two groups of them, and
which comes first depends on the lengths of the paths the compiler is given (docs/layout.md). Constructor and destructor
stand first: the destructor waits for RemoveManager, which it calls, and the scalar deleting destructor for the
destructor.
*/

#include "fold_CMGameSound8.h"
#include "CStreamSound.hpp"
#include "CEventGroup.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

inline CMGameSound8Base::CMGameSound8Base(IUnknown * outer) : outer(outer) {
}

inline ULONG __stdcall CMGameSound8Base::AddRef() {
	return _InterlockedIncrement((long *)&((CMGameSound8 *)this)->refCnt);
}

// Address: 0x00168130
// Status: matching
// Loads a file of effects into the sound chip; location says which of them are the reverb and the crosstalk
// (DSEFFECTIMAGELOC).
int __stdcall LoadEffectsImage(DWORD * soundSystem, char * fpath, UINT * location) {
	ISoundDirectSound * second;
	LPDIRECTSOUND directSound;
	HRESULT hr = ((IUnknown *)soundSystem)->QueryInterface(IID_ISoundDirectSound, (void * *)&second);
	if (hr >= 0) {
		hr = second->QueryDirectSound(g_directSound8, (void * *)&directSound);
		if (hr >= 0) {
			IFileStream * file;
			hr = OpenStream(0, NULL, fpath, 0, STREAM_OPEN_FILE, &file, NULL);
			if (hr >= 0) {
				ULONGLONG size;
				hr = file->GetLength(&size);
				if (hr >= 0) {
					DWORD length = (DWORD)size;
					BYTE * buffer = (BYTE *)operator new[](length);
					hr = file->Read(buffer, length, NULL, XMO_DIRECT);
					if (hr >= 0) {
						LPDSEFFECTIMAGEDESC desc;
						hr = IDirectSound_DownloadEffectsImage(directSound, buffer, length, (LPCDSEFFECTIMAGELOC)location, &desc);
					}
					operator delete[](buffer);
				}
				if (file != NULL) {
					file->Release();
					file = NULL;
				}
			}
			if (directSound != NULL) {
				IDirectSound_Release(directSound);
				directSound = NULL;
			}
		}
		if (second != NULL) {
			second->Release();
		}
	}
	return hr;
}

// Address: 0x001693E0
// Status: matching
CMGameSound8::CMGameSound8(IUnknown * outer)
 : CMGameSound8Base(outer), refCnt(1), window(0), directSound(NULL), audioFlags(0) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_libraryObjectCount);
}

// Address: 0x00168F60
// Status: matching
CMGameSound8::~CMGameSound8() {
	this->RemoveManager(-1);
	if (this->directSound != NULL) {
		IDirectSound_Release(this->directSound);
		this->directSound = NULL;
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_libraryObjectCount);
}


// Address: 0x001690A0
// Status: matching

// Address: 0x00168230
// Status: matching
// Symbol: ?Release@CMGameSound8Base@@UAGKXZ
ULONG __stdcall CMGameSound8Base::Release() {
	if (_InterlockedDecrement((long *)&((CMGameSound8 *)this)->refCnt) == 0) {
		delete (CMGameSound8 *)this;
		return 0;
	}
	return ((CMGameSound8 *)this)->refCnt;
}

// Address: 0x00168260
// Status: matching
// Copies a sound of a manager to another index of it.
HRESULT __stdcall CMGameSound8::CopySoundItem(UINT managerIndex, UINT itemIndex, UINT targetIndex) {
	CSoundManager * manager;
	HRESULT hr = this->GetManager(managerIndex, &manager);
	if (hr >= 0) {
		ISoundObject * item;
		hr = manager->GetSound(itemIndex, &item);
		if (hr >= 0) {
			ISoundObject * copy;
			hr = manager->MakeCopy(item, &copy);
			if (hr >= 0) {
				hr = manager->EnterSound(targetIndex, copy);
				if (copy != NULL) {
					copy->Release();
					copy = NULL;
				}
			}
			if (item != NULL) {
				item->Release();
				item = NULL;
			}
		}
		if (manager != NULL) {
			manager->Release();
		}
	}
	return hr;
}

// Address: 0x00168310
// Status: matching
// Symbol: ?QueryInterface@CMGameSound8@@UAGJABU_GUID@@PAPAX@Z
HRESULT __stdcall CMGameSound8::QueryInterface(REFIID riid, void * * out) {
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_ISoundSystem)) {
		*out = this;
		this->AddRef();
		return S_OK;
	}
	if (IsSameIID(riid, IID_ISoundDirectSound)) {
		ISoundDirectSound * second = this;
		*out = second;
		second->AddRef();
		return S_OK;
	}
	if (this->outer != NULL) {
		return this->outer->QueryInterface(riid, out);
	}
	*out = NULL;
	return E_NOINTERFACE;
}

// Address: 0x00168400
// Status: matching
HRESULT __stdcall CMGameSound8::QueryDirectSound(REFIID riid, void * * out) {
	if (this->directSound != NULL) {
		if (out != NULL) {
			if (IsSameIID(riid, g_directSound8)) {
				IDirectSound_AddRef(this->directSound);
				*out = this->directSound;
				return S_OK;
			}
			*out = NULL;
			return E_NOINTERFACE;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168480
// Status: matching
HRESULT __stdcall CMGameSound8::CreateDirectSound(DWORD window) {
	HRESULT hr;
	if (this->directSound != NULL) {
		hr = CO_E_ALREADYINITIALIZED;
	} else {
		this->audioFlags = XGetAudioFlags();
		this->window = window;
		hr = DirectSoundCreate(NULL, &this->directSound, NULL);
		if (hr >= 0) {
			DirectSoundUseFullHRTF();
			DWORD level = this->window;
			LPDIRECTSOUND sound = this->directSound;
			hr = IDirectSound_SetCooperativeLevel(sound, (HWND)level, DSSCL_EXCLUSIVE);
			if (hr >= 0) {
				IDirectSound_Compact(this->directSound);
			}
		}
	}
	return hr;
}

// Address: 0x001684E0
// Status: matching
HRESULT __stdcall CMGameSound8::GetSpeakerConfig(DWORD * config) {
	if (this->directSound != NULL) {
		return IDirectSound_GetSpeakerConfig(this->directSound, config);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168500
// Status: matching
HRESULT __stdcall CMGameSound8::GetCaps(DSCAPS * caps) {
	if (this->directSound != NULL) {
		if (caps != NULL) {
			IDirectSound_Compact(this->directSound);
			memset(caps, 0, sizeof(DSCAPS));
			LPDIRECTSOUND sound = this->directSound;
			return IDirectSound_GetCaps(sound, caps);
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168550
// Status: matching
// Lets every manager do its work, then commits the deferred settings. The result is the last manager's.
HRESULT __stdcall CMGameSound8::UpdateManagers() {
	if (this->managers.size() != 0) {
		HRESULT hr = S_OK;
		for (SoundManagerVector::iterator it = this->managers.begin(); it != this->managers.end(); ++it) {
			CSoundManager * manager = *it;
			if (manager != NULL) {
				hr = manager->UpdatePlayback();
			}
		}
		IDirectSound_CommitDeferredSettings(this->directSound);
		DirectSoundDoWork();
		return hr;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001685B0
// Status: matching
HRESULT __stdcall CMGameSound8::FillSoundParams(UINT index, UINT sound, SoundParameters * params) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->FillParams(sound, params);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168610
// Status: matching
HRESULT __stdcall CMGameSound8::ApplySoundParams(UINT index, UINT sound, const SoundParameters * params) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->ApplyParams(sound, params);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168670
// Status: matching
HRESULT __stdcall CMGameSound8::GetSoundState(UINT index, UINT sound, DWORD * flags) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->GetStateFlags(sound, flags);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001686D0
// Status: matching
HRESULT __stdcall CMGameSound8::StartSound(UINT index, UINT sound, DWORD flags) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->StartPlaying(sound, flags);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168730
// Status: matching
HRESULT __stdcall CMGameSound8::StopSoundItem(UINT index, UINT sound, DWORD flags) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->StopPlayback(sound, flags);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168790
// Status: matching
HRESULT __stdcall CMGameSound8::SetSoundPlayPosition(UINT index, UINT sound, int ms, int origin) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->SetPlayPosition(sound, ms, origin);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001687F0
// Status: matching
HRESULT __stdcall CMGameSound8::GetSoundPlayPosition(UINT index, UINT sound, LONGLONG * position, DWORD flags) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->GetPlayPosition(sound, position, flags);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168850
// Status: matching
HRESULT __stdcall CMGameSound8::SetSoundVolumeRange(UINT index, UINT sound, int minVolume, int maxVolume) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->SetVolumeRange(sound, minVolume, maxVolume);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001688B0
// Status: matching
HRESULT __stdcall CMGameSound8::CreateNotifiedSoundBuffer(UINT index, UINT sound) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->CreateNotifiedBuffer(sound);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168910
// Status: matching
HRESULT __stdcall CMGameSound8::ResetSound(UINT index, UINT sound) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->Reset(sound);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168970
// Status: matching
HRESULT __stdcall CMGameSound8::SetSoundFormat(UINT index, UINT sound, const WAVEFORMATEX * format) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->SetFormat(sound, format);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001689D0
// Status: matching
HRESULT __stdcall CMGameSound8::GetSoundFormat(UINT index, UINT sound, WAVEFORMATEX * * format) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->GetFormat(sound, format);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168A30
// Status: matching
HRESULT __stdcall CMGameSound8::ForwardNotImplemented(UINT index, UINT sound, DWORD value) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->CallNotImplemented(sound, value);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168A90
// Status: matching
HRESULT __stdcall CMGameSound8::PauseSound(UINT index, UINT sound, DWORD paused) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->SetPaused(sound, paused);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168AF0
// Status: matching
HRESULT __stdcall CMGameSound8::GetManager(UINT index, CSoundManager * * out) {
	if (this->managers.size() != 0) {
		if (out != NULL) {
			if (index < this->managers.size()) {
				CSoundManager * manager = this->managers[index];
				if (manager != NULL) {
					manager->AddRef();
					*out = manager;
					return S_OK;
				}
			}
			return DIERR_OBJECTNOTFOUND;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168B60
// Status: matching
HRESULT __stdcall CMGameSound8::ApplyGroupParams(UINT index, UINT group, const SoundParameters * params) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->ApplyParamsToGroup(group, params);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168BC0
// Status: matching
HRESULT __stdcall CMGameSound8::AddSoundBlock(UINT index, UINT sound, const SoundDesc * desc) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->AddBlock(sound, desc);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168C20
// Status: matching
HRESULT __stdcall CMGameSound8::AddSoundQueueEntry(UINT index, UINT sound, int offset, DWORD flags) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->AddQueueEntry(sound, offset, flags);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168C80
// Status: matching
HRESULT __stdcall CMGameSound8::StartSoundQueueEntry(UINT index, UINT sound, DWORD flags) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->StartQueueEntry(sound, flags);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168CE0
// Status: matching
HRESULT __stdcall CMGameSound8::GetSoundNextBlockIndex(UINT index, UINT sound, UINT * block) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->GetNextBlockIndex(sound, block);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168D40
// Status: matching
HRESULT __stdcall CMGameSound8::SetSoundNextBlock(UINT index, UINT sound, UINT block) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->SetNextBlock(sound, block);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168DA0
// Status: matching
HRESULT __stdcall CMGameSound8::SetSoundNotifyDescription(UINT index, UINT sound, const NotifyDescription * description) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->SetNotifyDescription(sound, description);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168E00
// Status: matching
HRESULT __stdcall CMGameSound8::GetSoundNotifyDescription(UINT index, UINT sound, NotifyDescription * description) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->GetNotifyDescription(sound, description);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168E60
// Status: matching
HRESULT __stdcall CMGameSound8::GetSoundLength(UINT index, UINT sound, LONGLONG * length, DWORD flags) {
	if (this->managers.size() != 0) {
		if (index < this->managers.size()) {
			CSoundManager * manager = this->managers[index];
			if (manager != NULL) {
				return manager->GetLength(sound, length, flags);
			}
		}
		return DIERR_OBJECTNOTFOUND;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00168EC0
// Status: matching
// Lets go of a manager, -1 of all of them. Its place stays, empty.
HRESULT __stdcall CMGameSound8::RemoveManager(int index) {
	if (index == -1) {
		for (SoundManagerVector::iterator it = this->managers.begin(); it != this->managers.end(); ++it) {
			CSoundManager * manager = *it;
			if (manager != NULL) {
				manager->Release();
				*it = NULL;
			}
		}
		this->managers.clear();
		return S_OK;
	}
	if ((UINT)index < this->managers.size()) {
		CSoundManager * manager = this->managers[index];
		if (manager != NULL) {
			manager->Release();
			this->managers[index] = NULL;
		}
	}
	return S_OK;
}

// Address: 0x00168FF0
// Status: matching
// Symbol: ?AddRef@CMGameSound8Base@@W3AGKXZ

// Address: 0x00169000
// Status: matching
// Symbol: ?Release@CMGameSound8Base@@W3AGKXZ

// Address: 0x00169010
// Status: matching
// Symbol: ?QueryInterface@CMGameSound8@@W3AGJABU_GUID@@PAPAX@Z

// Address: 0x00169020
// Status: matching
// Symbol: ?_Xlen@?$vector@PAUCSoundManager@@V?$allocator@PAUCSoundManager@@@std@@@std@@IBEXXZ

// Address: 0x001690C0
// Status: matching
// Symbol: ?_Insert_n@?$vector@PAUCSoundManager@@V?$allocator@PAUCSoundManager@@@std@@@std@@IAEXV?$_Ptrit@PAUCSoundManager@@HPAPAU1@AAPAU1@PAPAU1@AAPAU1@@2@IABQAUCSoundManager@@@Z

// Address: 0x00169360
// Status: matching
// Symbol: ?resize@?$vector@PAUCSoundManager@@V?$allocator@PAUCSoundManager@@@std@@@std@@QAEXIPAUCSoundManager@@@Z

// Address: 0x00169460
// Status: matching
// Makes the manager of an index, once.
HRESULT __stdcall CMGameSound8::CreateManager(UINT index, void * setup, CSoundManager * * out) {
	HRESULT hr;
	if (index >= this->managers.size() || this->managers[index] == NULL) {
		CSoundManager * manager = new CSoundManager(NULL);
		if (manager == NULL) {
			hr = E_OUTOFMEMORY;
		} else {
			hr = manager->InitSounds(this->directSound, (SoundSetup *)setup);
			if (hr >= 0) {
				if (index >= this->managers.size()) {
					this->managers.resize(index + 1, NULL);
				}
				this->managers[index] = manager;
				if (out != NULL) {
					manager->AddRef();
					*out = manager;
				}
			} else {
				manager->Release();
			}
		}
	} else {
		hr = CO_E_ALREADYINITIALIZED;
	}
	return hr;
}

// Address: 0x00265198
LONG g_libraryObjectCount = 0;

// LockServer counts in g_soundLockCount; nothing uses this one.
// Address: 0x0026519C
LONG g_libraryServerLocks = 0;

// Address: 0x001E38FC
extern const IID g_directSound8 = { 0xc50a7e93, 0xf395, 0x4834, { 0x9e, 0xf6, 0x7f, 0xa9, 0x9d, 0xe5, 9, 0x66 } };

// Address: 0x001E390C
extern const IID IID_CPositionNotifier = { 0x588211c7, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E391C
extern const IID IID_ISoundDirectSound = { 0x588211c6, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E392C
extern const IID g_soundManagerIid = { 0x588211c3, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E393C
extern const IID IID_ISoundObject = { 0x588211c2, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E394C
extern const IID IID_ISoundSystem = { 0x588211c1, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E395C
extern const IID CLSID_MGameSound8 = { 0x588211c0, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// The PCM formats. The game gives its sound manager the second one.
// Address: 0x001E396C
extern const WAVEFORMATEX g_pcmStereo44100_16 = { 1, 2, 44100, 176400, 4, 16, 0 };

// Address: 0x001E3980
extern const WAVEFORMATEX g_pcmStereo22050_16 = { 1, 2, 22050, 88200, 4, 16, 0 };

// Address: 0x001E3994
extern const WAVEFORMATEX g_pcmStereo11025_16 = { 1, 2, 11025, 44100, 4, 16, 0 };

// Address: 0x001E39A8
extern const WAVEFORMATEX g_pcmStereo44100_8 = { 1, 2, 44100, 88200, 2, 8, 0 };

// Address: 0x001E39BC
extern const WAVEFORMATEX g_pcmStereo22050_8 = { 1, 2, 22050, 44100, 2, 8, 0 };

// Address: 0x001E39D0
extern const WAVEFORMATEX g_pcmStereo11025_8 = { 1, 2, 11025, 22050, 2, 8, 0 };

// Address: 0x001E39E4
extern const WAVEFORMATEX g_pcmMono44100_16 = { 1, 1, 44100, 88200, 2, 16, 0 };

// Address: 0x001E39F8
extern const WAVEFORMATEX g_pcmMono22050_16 = { 1, 1, 22050, 44100, 2, 16, 0 };

// Address: 0x001E3A0C
extern const WAVEFORMATEX g_pcmMono11025_16 = { 1, 1, 11025, 22050, 2, 16, 0 };

// Address: 0x001E3A20
extern const WAVEFORMATEX g_pcmMono44100_8 = { 1, 1, 44100, 44100, 1, 8, 0 };

// Address: 0x001E3A34
extern const WAVEFORMATEX g_pcmMono22050_8 = { 1, 1, 22050, 22050, 1, 8, 0 };

// Address: 0x001E3A48
extern const WAVEFORMATEX g_pcmMono11025_8 = { 1, 1, 11025, 11025, 1, 8, 0 };
