/* JSRF Decompilation: MUSASHI/ISoundDirectSound.hpp
The second interface of the sound system: it hands out the IDirectSound the system made. */

#ifndef ISOUNDDIRECTSOUND_HPP
#define ISOUNDDIRECTSOUND_HPP

#include <xtl.h>

struct __declspec(novtable) ISoundDirectSound {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * out) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall QueryDirectSound(REFIID riid, void * * out) = 0;
};
extern const IID IID_ISoundDirectSound;
extern const IID g_directSound8;     // the id QueryDirectSound answers to

#endif
