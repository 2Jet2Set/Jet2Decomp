// CompileFlags: /O2 /Gy
/* CRI's DirectSound output (mwDs): the port of the CRI ADX library that owns one streaming IDirectSoundBuffer and a
   copy of its WAVEFORMATEX. A port is a 0x30 byte slot of a table of 16. */
#include <xtl.h>
#include "cri_mwsnd.h"

typedef struct {
	MWSND_IF *vtbl;
	Sint32 used;
	LPDIRECTSOUNDBUFFER dsb;
	WAVEFORMATEX wfx;
	Sint16 unused_0x1e;
	void *bufPtr;
	Sint32 nch;
	Sint32 curNch;
	Sint32 rewindOnPlay;
} RNADS;

typedef __int64 Sint64;

extern Sint32 mwg_ds_3dbuffer_flag;
extern MWSND_LIB_IF mwg_dslib_vtbl;
extern MWSND_IF mwg_ds_vtbl;

extern void mwRnaErrCallFunc(const char *msg, ...);
extern void mwlDsCopy1(Sint16 *dst, Sint16 *src, Sint32 nbyte);
extern void mwlDsCopy2(Sint16 *dst, Sint16 *src, Sint32 nbyte);

extern void *memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memcpy)
extern void *memset(void *, int, unsigned int);

// Address: 0x002728E0
Sint64 mwg_ds_wait_time;

// Address: 0x00272900
RNADS mwg_ds_obj[16];

// Address: 0x00272C00
LPDIRECTSOUND mwg_ds_dsound;
#pragma intrinsic(memset)

static const char *const volatile mwg_ds_build = "\nRNADS Ver.3.05 Build:Dec 10 2001 17:51:38\n";

// Address: 0x00141270
// Status: matching
void mwDsInit(void *ds)
{
	Sint32 i;
	(void)mwg_ds_build;
	mwg_ds_dsound = ds;
	for (i = 0; i < 16; i++) {
		mwg_ds_obj[i].used = 0;
		mwg_ds_obj[i].dsb = 0;
	}
	QueryPerformanceFrequency((LARGE_INTEGER *)&mwg_ds_wait_time);
	mwg_ds_wait_time = mwg_ds_wait_time / 1500;
}

// Address: 0x001412E0
// Status: matching
void mwDsFinish(void)
{
	Sint32 i;
	mwg_ds_dsound = 0;
	for (i = 0; i < 16; i++) {
		mwg_ds_obj[i].used = 0;
		mwg_ds_obj[i].dsb = 0;
	}
}

// Address: 0x00141300
// Status: matching
RNADS *mwlDsAlloc(void)
{
	RNADS *h = 0;
	Sint32 i;
	for (i = 0; i < 16; i++) {
		if (mwg_ds_obj[i].used == 0) {
			h = &mwg_ds_obj[i];
			break;
		}
	}
	return h;
}

void mwlDsFree(RNADS *h)
{
	h->used = 0;
}

// Address: 0x00141330
// Status: matching
void mwlDsMakeDmyWfx(Sint32 nch, WAVEFORMATEX *wfx)
{
	memset(wfx, 0, sizeof(WAVEFORMATEX));
	wfx->wFormatTag = 1;
	wfx->nChannels = (Uint16)nch;
	wfx->nSamplesPerSec = 44100;
	wfx->wBitsPerSample = 16;
	wfx->cbSize = 0;
	wfx->nBlockAlign = (Uint16)(nch * 2);
	wfx->nAvgBytesPerSec = wfx->nBlockAlign * 44100;
}

// Address: 0x00141380
// Status: matching
LPDIRECTSOUNDBUFFER mwlDsSetupBuf(Sint32 nch, Sint32 size)
{
	LPDIRECTSOUNDBUFFER buf = 0;
	WAVEFORMATEX wfx;
	DSBUFFERDESC desc;
	memset(&desc, 0, sizeof(desc));
	mwlDsMakeDmyWfx(nch, &wfx);
	desc.dwSize = sizeof desc;
	desc.dwFlags = 0x400a0;
	desc.lpwfxFormat = &wfx;
	desc.dwBufferBytes = size;
	if (mwg_ds_3dbuffer_flag == 1 && nch == 1)
		desc.dwFlags = 0x400b0;
	if (IDirectSound_CreateSoundBuffer(mwg_ds_dsound, &desc, &buf, 0) != 0) {
		mwRnaErrCallFunc("E1223:Cannot create DirectSoundBuffer in mwSndOpenPort");
		buf = 0;
	}
	IDirectSoundBuffer_SetHeadroom(buf, 0);
	return buf;
}

// Address: 0x00141470
// Symbol: _mwDsOpenPort
// Status: matching
MWSND mwDsOpenPort(Sint32 nch)
{
	RNADS *h;
	LPDIRECTSOUNDBUFFER buf;
	WAVEFORMATEX wfx;
	if (nch < 1 || nch > 2) {
		mwRnaErrCallFunc("E1221:Illigal parameter(MAXNCH) in mwSndOpenPort");
		return 0;
	}
	h = mwlDsAlloc();
	if (h == 0) {
		mwRnaErrCallFunc("E1222:Not enough instance(MWSND) in mwSndOpenPort");
		return 0;
	}
	h->vtbl = &mwg_ds_vtbl;
	buf = mwlDsSetupBuf(nch, nch << 15);
	if (buf == 0) {
		mwlDsFree(h);
		return 0;
	}
	h->dsb = buf;
	mwlDsMakeDmyWfx(nch, &wfx);
	h->wfx = wfx;
	h->curNch = nch;
	h->nch = nch;
	h->used = 1;
	return (MWSND)h;
}

// Address: 0x00141530
// Status: matching
void mwDsClosePort(MWSND snd)
{
	RNADS *h = (RNADS *)snd;
	if (h->used != 0) {
		if (h->dsb != 0) {
			IDirectSoundBuffer_Release(h->dsb);
			h->dsb = 0;
		}
		mwlDsFree(h);
	}
}

// Address: 0x00141560
// Status: matching
void mwDsPlay(MWSND snd)
{
	RNADS *h = (RNADS *)snd;
	DWORD freq;
	Sint64 t0, t1;
	if (h->used == 0)
		return;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return;
	}
	freq = h->wfx.nSamplesPerSec;
	if (IDirectSoundBuffer_SetFrequency(h->dsb, freq) == 0) {
		if (IDirectSoundBuffer_Play(h->dsb, 0, 0, 1) != 0)
			mwRnaErrCallFunc("E1226:IDirectSoundBuffer_Play return error in mwSndPlay");
		if (h->rewindOnPlay == 1) {
			if (IDirectSoundBuffer_SetCurrentPosition(h->dsb, 0) != 0)
				mwRnaErrCallFunc("E1227:IDirectSoundBuffer_SetCurrentPosition return error");
			h->rewindOnPlay = 0;
		}
		QueryPerformanceCounter((LARGE_INTEGER *)&t0);
		do {
			QueryPerformanceCounter((LARGE_INTEGER *)&t1);
		} while (t1 - t0 <= mwg_ds_wait_time);
	} else {
		mwRnaErrCallFunc("E1228:IDirectSoundBuffer_SetFrequency return error in mwSndPlay");
	}
}

// Address: 0x00141640
// Status: matching
// Symbol: _mwDsStop
void mwDsStop(MWSND snd)
{
	RNADS *h = (RNADS *)snd;
	Sint64 t0, t1;
	Uint32 status;
	if (h->used == 0)
		return;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return;
	}
	if (IDirectSoundBuffer_Stop(h->dsb) == 0) {
		QueryPerformanceCounter((LARGE_INTEGER *)&t0);
		IDirectSoundBuffer_GetStatus(h->dsb, &status);
		if (status != 0) {
			do {
				QueryPerformanceCounter((LARGE_INTEGER *)&t1);
				if (t0 - t1 > mwg_ds_wait_time)
					break;
				IDirectSoundBuffer_GetStatus(h->dsb, &status);
			} while (status != 0);
		}
	} else {
		mwRnaErrCallFunc("E1229:IDirectSoundBuffer_Stop return error in mwSndStop");
	}
}

// Address: 0x00141700
// Status: matching
Sint32 mwDsGetBufSize(MWSND snd)
{
	RNADS *h = (RNADS *)snd;
	void *p1, *p2;
	Uint32 len1, len2;
	if (IDirectSoundBuffer_Lock(h->dsb, 0, 4, &p1, &len1, &p2, &len2, 0) != 0) {
		mwRnaErrCallFunc("E1234:IDirectSoundBuffer_Lock return error");
		return 0;
	}
	IDirectSoundBuffer_Unlock(h->dsb, p1, len1, p2, len2);
	h->bufPtr = p1;
	return 0x8000 / h->wfx.wBitsPerSample * 8;
}

// Address: 0x00141780
// Status: matching
void mwDsSetNumChan(MWSND snd, Sint32 n)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return;
	}
	h->curNch = n;
}

// Address: 0x001417B0
// Status: matching
Sint32 mwDsGetPlayPos(MWSND snd, Sint32 ch)
{
	RNADS *h = (RNADS *)snd;
	Sint32 ret = 0;
	Uint32 play, write;
	if (h->used == 0)
		return 0;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return 0;
	}
	if (IDirectSoundBuffer_GetCurrentPosition(h->dsb, &play, &write) == 0)
		ret = play / (h->wfx.wBitsPerSample >> 3) / h->nch;
	return ret;
}

// Address: 0x00141810
// Status: matching
void mwDsSetSfreq(MWSND snd, Sint32 rate)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return;
	}
	h->wfx.nSamplesPerSec = rate;
}

// Address: 0x00141840
// Status: matching
Sint32 mwDsGetSfreq(MWSND snd)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return 0;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return 0;
	}
	return h->wfx.nSamplesPerSec;
}

// Address: 0x00141870
// Status: matching
void mwDsSetBitPerSmpl(MWSND snd, Sint32 bits)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return;
	}
	h->wfx.wBitsPerSample = (Uint16)bits;
}

// Address: 0x001418A0
// Status: matching
Sint32 mwDsGetBitPerSmpl(MWSND snd)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return 0;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return 0;
	}
	return h->wfx.wBitsPerSample;
}

// Address: 0x001418D0
// Status: matching
void mwDsSetVol(MWSND snd, Sint32 vol)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return;
	}
	if (IDirectSoundBuffer_SetVolume(h->dsb, vol * 10) != 0)
		mwRnaErrCallFunc("E1230:IDirectSoundBuffer_SetVolume return error in mwSndSetVol");
}

// Address: 0x00141910
// Status: matching
Sint32 mwDsGetVol(MWSND snd)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return 0;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return 0;
	}
	return 0;
}

// Address: 0x00141940
// Status: matching
void mwDsSetPan(MWSND snd, Sint32 ch, Sint32 pan)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return;
	}
}

// The linker folds it into mwDsGetVol.
Sint32 mwDsGetPan(MWSND snd, Sint32 ch)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return 0;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return 0;
	}
	return 0;
}

// Not in the image: unused, dropped by /OPT:REF.
void mwDsChangeSfreq(MWSND snd, Sint32 rate)
{
	RNADS *h = (RNADS *)snd;
	if (h->used == 0)
		return;
	if (h->dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return;
	}
	mwDsSetSfreq(snd, rate);
	if (IDirectSoundBuffer_SetFrequency(h->dsb, mwDsGetSfreq(snd)) != 0)
		mwRnaErrCallFunc("E1236:IDirectSoundBuffer_SetFrequency return error");
}

// The linker keeps one copy of the empty functions.
void mwDsSetExPrm(MWSND snd, Sint32 id, void *prm1, Sint32 prm2)
{
}

// Address: 0x00141960
// Status: matching
void mwDsGetExPrm(MWSND snd, Sint32 id, Sint32 *prm1, Sint32 *prm2)
{
	*prm1 = 0;
	*prm2 = 0;
}

// The copy for one channel, expanded at its one use.
void mwlDsCopy(void *dst, void *src, Sint32 nbyte)
{
	memcpy(dst, src, nbyte);
}

// Address: 0x00141980
// Status: matching
// The walking pointers are local copies of the arguments, declared before the count: that keeps
// their loads at entry, where walking the arguments themselves sinks them below the loop test.
void mwlDsCopy1(Sint16 *dst, Sint16 *src, Sint32 nbyte)
{
	Sint16 *d = dst;
	Sint16 *s = src;
	Sint32 n = (Uint32)(nbyte / 2) >> 1;
	while (n > 0) {
		*d = *s;
		d++;
		*d = *s;
		d++;
		s++;
		n--;
	}
}

// Address: 0x001419C0
// Status: matching
// Local copies of the arguments, as mwlDsCopy1.
void mwlDsCopy2(Sint16 *dst, Sint16 *src, Sint32 nbyte)
{
	Sint16 *d = dst;
	Sint16 *s = src;
	Sint32 n = (Uint32)(nbyte / 2) >> 1;
	while (n > 0) {
		*d = *s;
		s++;
		d += 2;
		n--;
	}
}

// Address: 0x00141A00
// Status: matching
// Three copy calls: the compiler pushes the two arguments they share ahead of the test and makes one call of the
// two to mwlDsCopy2.
void mwDsTrns(MWSND snd, Sint32 chan, Sint32 pos, void *src, Sint32 count)
{
	RNADS *h = (RNADS *)snd;
	void *p1, *p2;
	Uint32 len1, len2;
	LPDIRECTSOUNDBUFFER dsb;
	Sint32 bits, bytes, len, off;
	if (h->used == 0)
		return;
	dsb = h->dsb;
	if (dsb == 0) {
		mwRnaErrCallFunc("E1225:dsb(member in handle) is NULL");
		return;
	}
	bits = h->wfx.wBitsPerSample;
	bytes = bits * count / 8;
	if (bytes < 0x20)
		return;
	len = h->nch * bytes;
	off = bits * pos / 8 * h->nch;
	if (IDirectSoundBuffer_Lock(dsb, off, len, &p1, &len1, &p2, &len2, 0) != 0)
		mwRnaErrCallFunc("E1234:IDirectSoundBuffer_Lock return error");
	if (h->nch == 1) {
		mwlDsCopy(p1, src, len1);
	} else if (h->curNch == 1) {
		mwlDsCopy1((Sint16 *)p1, src, len1);
	} else if (chan != 0) {
		mwlDsCopy2((Sint16 *)p1 + 1, src, len1);
	} else {
		mwlDsCopy2((Sint16 *)p1, src, len1);
	}
	if (IDirectSoundBuffer_Unlock(dsb, p1, len1, p2, len2) != 0)
		mwRnaErrCallFunc("E1235:IDirectSoundBuffer_Unlock return error");
}

// Address: 0x00141B30
// Status: matching
void mwDsStopTrns(MWSND snd, Sint32 ch)
{
	RNADS *h = (RNADS *)snd;
	h->rewindOnPlay = 1;
}

// The linker folds it into mwDmyGetTrnsStat.
Sint32 mwDsGetTrnsStat(MWSND snd, Sint32 ch)
{
	return 1;
}

// Address: 0x00141B40
// Status: matching
Sint32 mwDsAdjstBufPause(MWSND snd, Sint32 pos, Sint32 *left)
{
	*left = 0;
	return 0;
}

// The linker keeps one copy of the functions that return 0.
Sint32 mwDsAdjstBufDscrd(MWSND snd)
{
	return 0;
}

// Address: 0x00141B50
// Status: matching
MWSND_LIB_IF *mwSndGetLibHn(void)
{
	return &mwg_dslib_vtbl;
}

// Address: 0x0022DC68
MWSND_LIB_IF mwg_dslib_vtbl = {
	0,
	0,
	0,
	mwDsInit,
	mwDsFinish,
	mwDsOpenPort,
};

// Address: 0x0022DC80
MWSND_IF mwg_ds_vtbl = {
	0,
	0,
	0,
	mwDsClosePort,
	mwDsPlay,
	mwDsStop,
	mwDsGetBufSize,
	mwDsSetNumChan,
	mwDsGetPlayPos,
	mwDsSetSfreq,
	mwDsGetSfreq,
	mwDsSetBitPerSmpl,
	mwDsGetBitPerSmpl,
	mwDsSetVol,
	mwDsGetVol,
	mwDsSetPan,
	mwDsGetPan,
	mwDsSetExPrm,
	mwDsGetExPrm,
	mwDsTrns,
	mwDsStopTrns,
	mwDsGetTrnsStat,
	mwDsAdjstBufPause,
	mwDsAdjstBufDscrd,
};

// Address: 0x002615E4
Sint32 mwg_ds_3dbuffer_flag = 0;
