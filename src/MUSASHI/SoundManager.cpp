// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/SoundManager.cpp
The manager of the sounds, CSoundManager (SoundSystemFactory.hpp).
*/

#include "stdafx.h"
#include "fold_SoundManager.h"
#include "CStreamSound.hpp"
#include "CEventGroup.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

// Address: 0x0016B100
// Status: matching
CSoundManager::CSoundManager(IUnknown * outer)
 : outer(outer), refCnt(1), directSound(NULL) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_libraryObjectCount);
}

// Address: 0x00169550
// Status: matching
ULONG __stdcall CSoundManager::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		if (this != NULL) {
			delete this;
		}
		return 0;
	}
	return this->refCnt;
}

// Address: 0x00169580
// Status: matching
HRESULT __stdcall CSoundManager::MakeCopy(ISoundObject * item, ISoundObject * * out) {
	if (item != NULL) {
		return item->MakeCopy(out);
	}
	return E_INVALIDARG;
}

// Address: 0x001695A0
// Status: matching
// Makes a sound from its description: another source of the sound at that index, a streamed sound when the description has
// the length of a region, otherwise one in a buffer. An original defect: with a wrong description the result is never set.
HRESULT __stdcall CSoundManager::CreateSound(SoundCreationEntry * desc) {
	HRESULT hr;
	SoundDesc record;
	if (this->directSound != NULL) {
		if (desc != NULL && desc->size == sizeof(SoundCreationEntry) && (desc->flags & SOUND_ENTRY_INDEX)) {
			DWORD flags = desc->flags;
			memset(&record, 0, sizeof(record));
			record.size = sizeof(record);
			record.directSound = this->directSound;
			record.flags = SOUND_DESC_DIRECT_SOUND | SOUND_DESC_BUFFER_LATER;
			if (flags & SOUND_ENTRY_BUFFER_FLAGS) {
				record.flags = SOUND_DESC_DIRECT_SOUND | SOUND_DESC_BUFFER_FLAGS | SOUND_DESC_BUFFER_LATER;
				record.bufferFlags = desc->bufferFlags;
			}
			if (flags & SOUND_ENTRY_MODULE) {
				record.flags |= SOUND_DESC_MODULE;
				record.module = desc->moduleOrFormat;
			} else if ((flags & SOUND_ENTRY_FORMAT) && desc->moduleOrFormat != 0) {
				record.flags |= SOUND_DESC_FORMAT;
				record.format = (WAVEFORMATEX *)desc->moduleOrFormat;
			}
			if (flags & SOUND_ENTRY_RESOURCE_TYPE) {
				record.flags |= SOUND_DESC_RESOURCE_TYPE;
				record.type = desc->typeOrDir;
			} else if ((flags & SOUND_ENTRY_DIRECTORY) && desc->typeOrDir != 0) {
				record.flags |= SOUND_DESC_DIRECTORY;
				strncpy(record.directory, (const char *)desc->typeOrDir, sizeof(record.directory));
				record.directory[sizeof(record.directory) - 1] = 0;
			}
			flags = desc->flags;
			if (flags & SOUND_ENTRY_RESOURCE_NAME) {
				record.flags |= SOUND_DESC_RESOURCE_NAME;
				record.name = desc->nameOrData;
			} else if ((flags & SOUND_ENTRY_DATA) && desc->nameOrData != 0) {
				record.flags |= SOUND_DESC_DATA;
				record.data = (void *)desc->nameOrData;
			} else if ((flags & SOUND_ENTRY_FILE_NAME) && desc->nameOrData != 0) {
				record.flags |= SOUND_DESC_FILE_NAME;
				strncpy(record.fileName, (const char *)desc->nameOrData, sizeof(record.fileName));
				record.fileName[sizeof(record.fileName) - 1] = 0;
			}
			flags = desc->flags;
			if (flags & SOUND_ENTRY_LANGUAGE) {
				record.flags |= SOUND_DESC_LANGUAGE;
				record.language = (WORD)desc->sizeOrLanguage;
			} else if ((flags & SOUND_ENTRY_DATA_SIZE) && desc->sizeOrLanguage != 0) {
				record.flags |= SOUND_DESC_DATA_SIZE;
				record.dataSize = desc->sizeOrLanguage;
			} else if ((flags & SOUND_ENTRY_REGION_LENGTH) && desc->sizeOrLanguage != 0) {
				record.flags |= SOUND_DESC_REGION_LENGTH;
				record.regionLength = desc->sizeOrLanguage;
			}
			if ((flags & SOUND_ENTRY_ALGORITHM) && desc->algorithmGuid != NULL) {
				record.flags |= SOUND_DESC_ALGORITHM;
				record.algorithmGuid[0] = desc->algorithmGuid[0];
				record.algorithmGuid[1] = desc->algorithmGuid[1];
				record.algorithmGuid[2] = desc->algorithmGuid[2];
				record.algorithmGuid[3] = desc->algorithmGuid[3];
			}
			if (flags & SOUND_ENTRY_START_FLAGS) {
				record.defaultStartFlags = desc->startFlags;
			}
			if ((flags & SOUND_ENTRY_START_FLAGS) && (desc->startFlags & SOUND_START_COPY)) {
				record.copyCount = desc->copyCount;
			}
			if (flags & SOUND_ENTRY_SOURCE) {
				ISoundObject * item;
				if (this->GetSound(desc->source, &item) >= 0) {
					item->AddRef();
					record.flags |= SOUND_DESC_OBJECT;
					record.object = item;
					if (item != NULL) {
						item->Release();
					}
				}
			}
			if (desc->flags & SOUND_ENTRY_ADD_SOURCE) {
				ISoundObject * existing;
				hr = this->GetSound(desc->index, &existing);
				if (hr >= 0) {
					hr = existing->AddBlock(&record);
					if (hr >= 0 && !(desc->flags & SOUND_ENTRY_BUFFER_LATER)) {
						hr = existing->CreateNotifiedBuffer();
					}
					if (existing != NULL) {
						existing->Release();
					}
				}
			} else {
				ISoundObject * object;
				if (record.flags & SOUND_DESC_REGION_LENGTH) {
					object = new CStreamSound(NULL);
				} else {
					object = new CSoundBuffer(NULL);
				}
				if (object == NULL) {
					hr = E_OUTOFMEMORY;
				} else {
					hr = object->InitFromDesc(&record);
					if (hr >= 0) {
						if (!(desc->flags & SOUND_ENTRY_BUFFER_LATER)) {
							hr = object->CreateNotifiedBuffer();
						}
						if (hr >= 0) {
							hr = this->EnterSound(desc->index, object);
							if (hr >= 0 && (desc->flags & SOUND_ENTRY_GROUP)) {
								this->AddSoundToGroup(desc->group, object);
							}
						}
					}
					object->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169960
// Status: matching
HRESULT __stdcall CSoundManager::FillParams(DWORD index, SoundParameters * params) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->FillParams(params);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x001699B0
// Status: matching
HRESULT __stdcall CSoundManager::GetStateFlags(DWORD index, DWORD * flags) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->GetStateFlags(flags);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169A00
// Status: matching
HRESULT __stdcall CSoundManager::GetPlayPosition(DWORD index, LONGLONG * position, DWORD flags) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->GetPlayPosition(position, flags);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169A60
// Status: matching
HRESULT __stdcall CSoundManager::GetFormat(DWORD index, WAVEFORMATEX * * format) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->GetFormat(format);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169AB0
// Status: matching
HRESULT __stdcall CSoundManager::AddBlock(DWORD index, const SoundDesc * desc) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->AddBlock(desc);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169B00
// Status: matching
HRESULT __stdcall CSoundManager::AddQueueEntry(DWORD index, int offset, DWORD flags) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->AddQueueEntry(offset, flags);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169B60
// Status: matching
HRESULT __stdcall CSoundManager::StartQueueEntry(DWORD index, DWORD flags) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->StartQueueEntry(flags);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169BB0
// Status: matching
HRESULT __stdcall CSoundManager::GetNextBlockIndex(DWORD index, UINT * block) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->GetNextBlockIndex(block);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169C00
// Status: matching
HRESULT __stdcall CSoundManager::SetNextBlock(DWORD index, UINT block) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->SetNextBlock(block);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169C50
// Status: matching
HRESULT __stdcall CSoundManager::SetNotifyDescription(DWORD index, const NotifyDescription * description) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->SetNotifyDescription(description);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169CA0
// Status: matching
HRESULT __stdcall CSoundManager::GetNotifyDescription(DWORD index, NotifyDescription * description) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->GetNotifyDescription(description);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169CF0
// Status: matching
HRESULT __stdcall CSoundManager::GetLength(DWORD index, LONGLONG * length, DWORD flags) {
	HRESULT hr;
	if (this->directSound != NULL) {
		ISoundObject * item;
		hr = this->GetSound(index, &item);
		if (hr >= 0) {
			hr = item->GetLength(length, flags);
			if (item != NULL) {
				item->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169D50
// Status: matching
HRESULT __stdcall CSoundManager::QueryInterface(REFIID riid, void * * out) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, g_soundManagerIid)) {
		*out = this;
		this->AddRef();
		hr = S_OK;
	} else if (this->outer != NULL) {
		hr = this->outer->QueryInterface(riid, out);
	} else {
		*out = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x00169DE0
// Status: matching
// Makes the sounds of the setup; when one fails all go. An original defect: without entries the result is never set.
HRESULT __stdcall CSoundManager::InitSounds(LPDIRECTSOUND directSound, SoundSetup * setup) {
	HRESULT result;
	HRESULT hr;
	UINT i;
	if (this->directSound != NULL) {
		result = CO_E_ALREADYINITIALIZED;
	} else if (directSound == NULL || setup == NULL || setup->size != 0xC) {
		result = E_INVALIDARG;
	} else {
		directSound->AddRef();
		this->directSound = directSound;
		for (i = 0; i < setup->count; i++) {
			hr = this->CreateSound(&setup->entries[i]);
			if (hr < 0) {
				break;
			}
		}
		result = hr;
		if (0 > hr) {
			this->RemoveSound(NULL);
			if (hr < 0 && this->directSound != NULL) {
				this->directSound->Release();
				this->directSound = NULL;
			}
		}
	}
	return result;
}

// Address: 0x00169E90
// Status: matching
// The sound at an index, with a reference. It is read through begin() + index: operator[] would be another instance, and
// the function would wait for it.
HRESULT __stdcall CSoundManager::GetSound(UINT index, ISoundObject * * out) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (out != NULL) {
			if (index < this->sounds.size()) {
				ISoundObject * item = *(this->sounds.begin() + index);
				if (item != NULL) {
					item->AddRef();
					*out = item;
					return S_OK;
				}
			}
			*out = NULL;
		}
		hr = DIERR_OBJECTNOTFOUND;
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169EF0
// Status: matching
// An original defect: a sound that was taken out of the group is NULL there, and is called all the same.
HRESULT __stdcall CSoundManager::ApplyParamsToGroup(UINT group, const SoundParameters * params) {
	HRESULT hr;
	if (group < this->groups.size()) {
		SoundObjectVector * sounds = &this->groups[group];
		for (SoundObjectVector::iterator it = sounds->begin(); it != this->groups[group].end(); ++it) {
			ISoundObject * item = *it;
			item->ApplyParams(params);
		}
		hr = S_OK;
	} else {
		hr = E_FAIL;
	}
	return hr;
}

// Address: 0x00169F50
// Status: matching
// The result is the last sound's.
HRESULT __stdcall CSoundManager::UpdatePlayback() {
	HRESULT hr;
	if (this->directSound != NULL) {
		hr = S_OK;
		for (SoundObjectVector::iterator it = this->sounds.begin(); it != this->sounds.end(); ++it) {
			ISoundObject * item = *it;
			if (item != NULL) {
				hr = item->UpdatePlayback();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00169FA0
// Status: matching
HRESULT __stdcall CSoundManager::ApplyParams(int index, const SoundParameters * params) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->ApplyParams(params);
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->ApplyParams(params);
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A030
// Status: matching
HRESULT __stdcall CSoundManager::StartPlaying(int index, DWORD flags) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->StartPlaying(flags);
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->StartPlaying(flags);
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A0C0
// Status: matching
HRESULT __stdcall CSoundManager::StopPlayback(int index, DWORD flags) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->StopPlayback(flags);
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->StopPlayback(flags);
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A150
// Status: matching
HRESULT __stdcall CSoundManager::SetPlayPosition(int index, int ms, int origin) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->SetPlayPosition(ms, origin);
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->SetPlayPosition(ms, origin);
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A1F0
// Status: matching
HRESULT __stdcall CSoundManager::SetVolumeRange(int index, int minVolume, int maxVolume) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->SetVolumeRange(minVolume, maxVolume);
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->SetVolumeRange(minVolume, maxVolume);
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A290
// Status: matching
HRESULT __stdcall CSoundManager::CreateNotifiedBuffer(int index) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->CreateNotifiedBuffer();
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->CreateNotifiedBuffer();
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A310
// Status: matching
HRESULT __stdcall CSoundManager::Reset(int index) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->Reset();
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->Reset();
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A390
// Status: matching
HRESULT __stdcall CSoundManager::SetFormat(int index, const WAVEFORMATEX * format) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->SetFormat(format);
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->SetFormat(format);
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A420
// Status: matching
HRESULT __stdcall CSoundManager::CallNotImplemented(int index, DWORD value) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->NotImplemented(value);
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->NotImplemented(value);
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A4B0
// Status: matching
HRESULT __stdcall CSoundManager::SetPaused(int index, DWORD paused) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (index == -1) {
			for (SoundObjectVector::iterator it = this->sounds.begin() + 1; it != this->sounds.end(); ) {
				ISoundObject * sound = *it++;
				if (sound != NULL) {
					sound->SetPaused(paused);
				}
			}
			hr = S_OK;
		} else {
			ISoundObject * item;
			hr = this->GetSound(index, &item);
			if (hr >= 0) {
				hr = item->SetPaused(paused);
				if (item != NULL) {
					item->Release();
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A540
// Status: matching
// Symbol: ?copy@std@@YAPAPAUISoundObject@@V?$_Ptrit@PAUISoundObject@@HPBQAU1@ABQAU1@PAPAU1@AAPAU1@@1@0PAPAU2@@Z

// Address: 0x0016A570
// Status: matching
// Symbol: ?_Ucopy@?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@IAEPAPAUISoundObject@@V?$_Ptrit@PAUISoundObject@@HPAPAU1@AAPAU1@PAPAU1@AAPAU1@@2@0PAPAU3@@Z

// Address: 0x0016A5A0
// Status: matching
// Symbol: ?_Ucopy@?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@IAEPAPAUISoundObject@@V?$_Ptrit@PAUISoundObject@@HPBQAU1@ABQAU1@PAPAU1@AAPAU1@@2@0PAPAU3@@Z

// Address: 0x0016A5C0
// Status: matching
// Lets go of a sound, NULL of all of them, in the groups too.
HRESULT __stdcall CSoundManager::RemoveSound(ISoundObject * item) {
	HRESULT hr;
	if (this->directSound != NULL) {
		this->RemoveSoundFromGroups(item);
		if (item != NULL) {
			SoundObjectVector::iterator it = this->sounds.begin();
			SoundObjectVector::iterator last = this->sounds.end();
			hr = DIERR_OBJECTNOTFOUND;
			for (; it != last; ++it) {
				if (*it == item) {
					if (*it != NULL) {
						(*it)->Release();
						*it = NULL;
					}
					hr = S_OK;
					break;
				}
			}
		} else {
			SoundObjectVector::iterator it = this->sounds.begin();
			for (; it != this->sounds.end(); ++it) {
				if (*it != NULL) {
					(*it)->Release();
					*it = NULL;
				}
			}
			this->sounds.clear();
			hr = S_OK;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016A680
// Status: matching
// Symbol: ?_Xlen@?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@IBEXXZ

// Address: 0x0016A700
// Status: matching
// Symbol: ?destroy@?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@std@@QAEXPAV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@2@@Z

// Address: 0x0016A730
// Status: matching
// Symbol: ?_Buy@?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@IAE_NI@Z

// Address: 0x0016A790
// Status: matching
// Symbol: ?_Insert_n@?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@IAEXV?$_Ptrit@PAUISoundObject@@HPAPAU1@AAPAU1@PAPAU1@AAPAU1@@2@IABQAUISoundObject@@@Z

// Address: 0x0016AA30
// Status: matching
// Symbol: ??0?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@QAE@ABV01@@Z

// Address: 0x0016AAD0
// Status: matching
// Symbol: ??4?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@QAEAAV01@ABV01@@Z

// Address: 0x0016AC10
// Status: matching
// Symbol: ?_Copy_opt@std@@YAPAV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@1@V?$_Ptrit@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@HPAV12@AAV12@PAV12@AAV12@@1@0PAV21@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0016AC50
// Status: matching
// Symbol: ?_Destroy_range@std@@YAXPAV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@1@0AAV?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0016AC90
// Status: matching
// Symbol: ?_Copy_backward_opt@std@@YA?AV?$_Ptrit@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@HPAV12@AAV12@PAV12@AAV12@@1@V21@00U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0016ACD0
// Status: matching
// Symbol: ?resize@?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@QAEXIPAUISoundObject@@@Z

// Address: 0x0016AD50
// Status: matching
// Symbol: ?fill@std@@YAXV?$_Ptrit@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@HPAV12@AAV12@PAV12@AAV12@@1@0ABV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@1@@Z

// Address: 0x0016AD80
// Status: matching
// Symbol: ?copy_backward@std@@YA?AV?$_Ptrit@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@HPAV12@AAV12@PAV12@AAV12@@1@V21@00@Z

// Address: 0x0016ADC0
// Status: matching
// Symbol: ?_Uninit_copy@std@@YAPAV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@1@V?$_Ptrit@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@HPAV12@AAV12@PAV12@AAV12@@1@0PAV21@AAV?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0016AE50
// Status: matching
// Puts a sound at an index, which must be free.
HRESULT __stdcall CSoundManager::EnterSound(UINT index, ISoundObject * sound) {
	if (this->directSound != NULL) {
		if (index >= this->sounds.size()) {
			UINT grow = index - this->sounds.size() + 1;
			this->sounds.resize(this->sounds.size() + grow, NULL);
		}
		if (this->sounds[index] != NULL) {
			return E_FAIL;
		}
		if (sound != NULL) {
			sound->AddRef();
		}
		this->sounds[index] = sound;
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0016AEF0
// Status: matching
// Symbol: ?push_back@?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@QAEXABQAUISoundObject@@@Z

// Address: 0x0016AF60
// Status: matching
// Symbol: ?_Destroy@?$vector@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@V?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@2@@std@@IAEXPAV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@2@0@Z

// Address: 0x0016AF80
// Status: matching
// Symbol: ?_Uninit_fill_n@std@@YAXPAV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@1@IABV21@AAV?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0016B010
// Status: matching
// Symbol: ?erase@?$vector@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@V?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@2@@std@@QAE?AV?$_Ptrit@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@HPAV12@AAV12@PAV12@AAV12@@2@V32@0@Z

// Address: 0x0016B060
// Status: matching
// Symbol: ?_Ucopy@?$vector@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@V?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@2@@std@@IAEPAV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@2@V?$_Ptrit@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@HPAV12@AAV12@PAV12@AAV12@@2@0PAV32@@Z

// Address: 0x0016B0D0
// Status: matching
// Symbol: ?_Ufill@?$vector@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@V?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@2@@std@@IAEPAV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@2@PAV32@IABV32@@Z

// Address: 0x0016B5C0
// Status: matching

// Address: 0x0016B5E0
// Status: matching
// Symbol: ?resize@?$vector@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@V?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@2@@std@@QAEXIV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@2@@Z

// Address: 0x0016B6A0
// Status: matching
// Symbol: ?resize@?$vector@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@V?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@2@@std@@QAEXI@Z

// Address: 0x0016B6D0
// Status: matching
HRESULT __stdcall CSoundManager::AddSoundToGroup(UINT group, ISoundObject * sound) {
	if (group >= this->groups.size()) {
		this->groups.resize(group + 1);
	}
	this->groups[group].push_back(sound);
	return S_OK;
}

// Address: 0x0016B180
// Status: matching
CSoundManager::~CSoundManager() {
	CSoundManager::RemoveSound(NULL);
	if (this->directSound != NULL) {
		this->directSound->Release();
		this->directSound = NULL;
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_libraryObjectCount);
}

// Address: 0x0016B240
// Status: matching
// Takes a sound out of its group, NULL all of them. Its place stays, empty.
HRESULT __stdcall CSoundManager::RemoveSoundFromGroups(ISoundObject * sound) {
	if (sound != NULL) {
		for (SoundGroupList::iterator group = this->groups.begin(); group != this->groups.end(); ++group) {
			for (SoundObjectVector::iterator it = group->begin(); it != group->end(); ++it) {
				if (*it == sound) {
					*it = NULL;
					return S_OK;
				}
			}
		}
	} else {
		this->groups.clear();
	}
	return S_OK;
}

// Address: 0x0016B2D0
// Status: matching
// Symbol: ?_Insert_n@?$vector@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@V?$allocator@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@@2@@std@@IAEXV?$_Ptrit@V?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@HPAV12@AAV12@PAV12@AAV12@@2@IABV?$vector@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@2@@Z

