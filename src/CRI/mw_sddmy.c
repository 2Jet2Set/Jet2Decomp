// CompileFlags: /O2 /Gy
/* CRI's silent sound output (rnadmy, "RNADMY Ver.3.01 Build:Dec 10 2001"), which mwRna uses when there is no real
   one: a table of sixteen ports and a clock (mwTmrGetTime, microseconds, mw_rnatm.c) converted to sample positions at
   44100 Hz. */
#include "cri_mwsnd.h"

typedef struct {
	MWSND_IF *vtbl;
	Sint32 used;
	Sint32 paused;
	Sint32 freq;
	Sint32 size;
	Sint32 startPos;
	Sint32 stopPos;
	Sint32 curPos;
} RNADMY;

extern MWSND_IF mwg_dmy_vtbl;
extern Uint32 (*mwg_dmy_tmr_func)(void);

// Address: 0x0026A080
RNADMY mwg_dmy_obj[16];
static const char *const volatile mwg_dmy_build = "\nRNADMY Ver.3.01 Build:Dec 10 2001 17:51:38\n";

// Address: 0x001432C0
// Status: matching
// Clears the use flag of every driver object.
void mwDmyInit(void *obj)
{
	Sint32 i;
	(void)mwg_dmy_build;
	for (i = 0; i < 16; i++)
		mwg_dmy_obj[i].used = 0;
}

// Address: 0x001432F0
// Status: matching
// Clears the use flag of every driver object (the original
// jumps into the aligned loop at 0x143300).
void mwDmyFinish(void)
{
	Sint32 i;
	for (i = 0; i < 16; i++)
		mwg_dmy_obj[i].used = 0;
}

RNADMY *mwlDmyAlloc(void)
{
	RNADMY *d = 0;
	Sint32 i;
	for (i = 0; i < 16; i++) {
		if (mwg_dmy_obj[i].used == 0) {
			d = &mwg_dmy_obj[i];
			break;
		}
	}
	return d;
}

void mwlDmyFree(RNADMY *d)
{
	memset(d, 0, sizeof(RNADMY));
	d->used = 0;
}

// Address: 0x00143320
// Status: matching
// Takes the first free object (no free object leaves a null pointer, which is then written: original defect) and
// sets it up for 44100 Hz with a 0x4000 byte buffer.
MWSND mwDmyOpenPort(Sint32 maxnch)
{
	RNADMY *d = mwlDmyAlloc();
	d->startPos = 0;
	d->stopPos = 0;
	d->curPos = 0;
	d->paused = 0;
	d->vtbl = &mwg_dmy_vtbl;
	d->freq = 44100;
	d->size = 0x4000;
	d->used = 1;
	return (MWSND)d;
}

// Address: 0x00143380
// Status: matching
void mwDmyClosePort(MWSND snd)
{
	mwlDmyFree((RNADMY *)snd);
}

// Address: 0x001433A0
// Status: matching
// Latches the play position in samples (the clock converted to
// 44100 Hz; in state 1 the frozen value of stopPos).
void mwDmyPlay(MWSND snd)
{
	RNADMY *d = (RNADMY *)snd;
	Uint32 t = 0;
	if (mwg_dmy_tmr_func != 0)
		t = mwg_dmy_tmr_func();
	if (d->paused == 1) {
		d->startPos = d->stopPos;
		return;
	}
	d->startPos = (Sint32)((double)t * 0.0441);
}

// Address: 0x001433F0
// Status: matching
// Records the start position in samples from the clock.
void mwDmyStop(MWSND snd)
{
	RNADMY *d = (RNADMY *)snd;
	Uint32 t = 0;
	if (mwg_dmy_tmr_func != 0)
		t = mwg_dmy_tmr_func();
	d->stopPos = (Sint32)((double)t * 0.0441);
}

// Address: 0x00143430
// Status: matching
// Buffer size in bytes.
Sint32 mwDmyGetBufSize(MWSND snd)
{
	return 0x4000;
}

// The linker keeps one copy of the empty functions.
void mwDmySetNumChan(MWSND snd, Sint32 nch)
{
}

// Address: 0x00143440
// Status: matching
// Write position; returns the offset in the ring buffer of
// the samples played since the latched position.
Sint32 mwDmyGetPlayPos(MWSND snd, Sint32 ch)
{
	RNADMY *d = (RNADMY *)snd;
	Uint32 t = 0;
	Sint32 v;
	if (mwg_dmy_tmr_func != 0)
		t = mwg_dmy_tmr_func();
	v = -d->startPos - (Sint32)((double)t * -0.0441);
	d->curPos = v;
	return (Uint32)v % (Uint32)d->size;
}

// Address: 0x00143490
// Status: matching
// Sets the sampling rate.
void mwDmySetSfreq(MWSND snd, Sint32 freq)
{
	RNADMY *d = (RNADMY *)snd;
	d->freq = freq;
}

// The linker folds it into ADXPD_GetStat.
Sint32 mwDmyGetSfreq(MWSND snd)
{
	return ((RNADMY *)snd)->freq;
}

// The linker keeps one copy of the empty functions.
void mwDmySetBitPerSmpl(MWSND snd, Sint32 bps)
{
}

// Address: 0x001434A0
// Status: matching
Sint32 mwDmyGetBitPerSmpl(MWSND snd)
{
	return 16;
}

// The linker keeps one copy of the empty functions.
void mwDmySetVol(MWSND snd, Sint32 vol)
{
}

// The linker keeps one copy of the functions that return 0.
Sint32 mwDmyGetVol(MWSND snd)
{
	return 0;
}

// The linker keeps one copy of the empty functions.
void mwDmySetPan(MWSND snd, Sint32 ch, Sint32 pan)
{
}

// The linker keeps one copy of the functions that return 0.
Sint32 mwDmyGetPan(MWSND snd, Sint32 ch)
{
	return 0;
}

// The linker keeps one copy of the empty functions.
void mwDmySetExPrm(MWSND snd, Sint32 id, void *prm1, Sint32 prm2)
{
}

// The linker folds it into mwDsGetExPrm.
void mwDmyGetExPrm(MWSND snd, Sint32 id, Sint32 *prm1, Sint32 *prm2)
{
	*prm1 = 0;
	*prm2 = 0;
}

// The linker keeps one copy of the empty functions.
void mwDmyTrns(MWSND snd, Sint32 ch, Sint32 pos, void *data, Sint32 nsmpl)
{
}

// The linker keeps one copy of the empty functions.
void mwDmyStopTrns(MWSND snd, Sint32 ch)
{
}

// Address: 0x001434B0
// Status: matching
Sint32 mwDmyGetTrnsStat(MWSND snd, Sint32 ch)
{
	return 1;
}

// Address: 0x001434C0
// Status: matching
Sint32 mwDmyAdjstBufPause(MWSND snd, Sint32 pos, Sint32 *left)
{
	RNADMY *d = (RNADMY *)snd;
	d->paused = 1;
	return 0;
}

// The linker keeps one copy of the functions that return 0.
Sint32 mwDmyAdjstBufDscrd(MWSND snd)
{
	return 0;
}

// Address: 0x0022DD20
MWSND_LIB_IF mwg_dmylib_vtbl = {
	0,
	0,
	0,
	mwDmyInit,
	mwDmyFinish,
	mwDmyOpenPort,
};

// Address: 0x0022DD38
MWSND_IF mwg_dmy_vtbl = {
	0,
	0,
	0,
	mwDmyClosePort,
	mwDmyPlay,
	mwDmyStop,
	mwDmyGetBufSize,
	mwDmySetNumChan,
	mwDmyGetPlayPos,
	mwDmySetSfreq,
	mwDmyGetSfreq,
	mwDmySetBitPerSmpl,
	mwDmyGetBitPerSmpl,
	mwDmySetVol,
	mwDmyGetVol,
	mwDmySetPan,
	mwDmyGetPan,
	mwDmySetExPrm,
	mwDmyGetExPrm,
	mwDmyTrns,
	mwDmyStopTrns,
	mwDmyGetTrnsStat,
	mwDmyAdjstBufPause,
	mwDmyAdjstBufDscrd,
};
