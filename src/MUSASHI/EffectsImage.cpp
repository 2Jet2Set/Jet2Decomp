// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/EffectsImage.cpp
Loads the effects of the sound chip; the sound library's ids and its PCM formats.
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
