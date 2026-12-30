// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/EffectsImage.cpp
Loads the effects of the sound chip.
*/

#include "stdafx.h"
#include "CWave.hpp"
#include "ISoundDirectSound.hpp"
#include "ISoundSystem.hpp"

// Address: 0x00168130
// Status: matching
// Loads a file of effects into the sound chip; location says which of them are the reverb and the crosstalk.
HRESULT __stdcall LoadEffectsImage(ISoundSystem * soundSystem, const char * path, LPCDSEFFECTIMAGELOC location) {
	ISoundDirectSound * second;
	LPDIRECTSOUND directSound;
	HRESULT hr = soundSystem->QueryInterface(IID_ISoundDirectSound, (void * *)&second);
	if (hr >= 0) {
		hr = second->QueryDirectSound(g_directSound8, (void * *)&directSound);
		if (hr >= 0) {
			IFileStream * file;
			hr = OpenStream(0, NULL, path, 0, STREAM_OPEN_FILE, &file, NULL);
			if (hr >= 0) {
				ULONGLONG size;
				hr = file->GetLength(&size);
				if (hr >= 0) {
					DWORD length = (DWORD)size;
					BYTE * buffer = (BYTE *)operator new[](length);
					hr = file->Read(buffer, length, NULL, XMO_DIRECT);
					if (hr >= 0) {
						LPDSEFFECTIMAGEDESC desc;
						hr = directSound->DownloadEffectsImage(buffer, length, location, &desc);
					}
					operator delete[](buffer);
				}
				if (file != NULL) {
					file->Release();
					file = NULL;
				}
			}
			if (directSound != NULL) {
				directSound->Release();
				directSound = NULL;
			}
		}
		if (second != NULL) {
			second->Release();
		}
	}
	return hr;
}
