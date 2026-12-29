/* JSRF Decompilation: MUSASHI/ISoundDirectSound.hpp
The second interface of MUSASHI's sound system (SoundSystemFactory); the game asks for it (interface id 0x001E391C) to get
the IDirectSound the system made. */

#ifndef ISOUNDDIRECTSOUND_HPP
#define ISOUNDDIRECTSOUND_HPP

#include <xtl.h>

// The second interface (vtable 0x001E3A5C at +4); the sound system overrides its slot 3 (0x00168400).
struct __declspec(novtable) ISoundDirectSound {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * out) = 0;   // 0x00169010 thunk
	virtual ULONG   __stdcall AddRef() = 0;                                        // 0x00168FF0 thunk
	virtual ULONG   __stdcall Release() = 0;                                  // 0x00169000 thunk
	virtual HRESULT __stdcall QueryDirectSound(const IID * riid, void * * out) = 0;   // slot 3: the IDirectSound
};
extern const IID IID_ISoundDirectSound;
extern const IID g_directSound8;     // the id QueryDirectSound answers to

#endif
