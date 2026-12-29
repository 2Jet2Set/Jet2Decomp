// CompileFlags: /O2 /Gy
/* CRI's silent sound output (rnadmy, "RNADMY Ver.3.01 Build:Dec 10 2001"), which mwRna uses when there is no real
   one: a table of sixteen ports and a clock (mwTmrGetTime, microseconds, mw_rnatm.c) converted to sample positions at
   44100 Hz. */
#include "fold_mw_sddmy.h"
#include "cri_ext.h"

typedef struct {
	void *vtbl;
	Sint32 used;
	Sint32 paused;
	Sint32 freq;
	Sint32 size;
	Sint32 startPos;
	Sint32 stopPos;
	Sint32 curPos;
} RNADMY;

extern RNADMY mwg_dmy_obj[16];
extern void *mwg_dmy_vtbl[24];
extern Uint32 (*mwg_dmy_tmr_func)(void);
static const char *const volatile mwg_dmy_build = "\nRNADMY Ver.3.01 Build:Dec 10 2001 17:51:38\n";

// Address: 0x001432C0
// Status: matching
// Lock-interface slot 3: clears the use flag of every driver object.
void mwDmyInit(void)
{
	Sint32 i;
	(void)mwg_dmy_build;
	for (i = 0; i < 16; i++)
		mwg_dmy_obj[i].used = 0;
}

// Address: 0x001432F0
// Status: matching
// Lock-interface slot 4: clears the use flag of every driver object (the original
// jumps into the aligned loop at 0x143300).
void mwDmyFinish(void)
{
	Sint32 i;
	for (i = 0; i < 16; i++)
		mwg_dmy_obj[i].used = 0;
}

// Address: 0x00143320
// Status: matching
// Lock-interface slot 5: takes the first free driver object (no free object leaves
// a null pointer, which is then written: original defect) and sets it up for 44100 Hz
// with a 0x4000 byte buffer.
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
	d->startPos = 0;
	d->stopPos = 0;
	d->curPos = 0;
	d->paused = 0;
	d->vtbl = mwg_dmy_vtbl;
	d->freq = 44100;
	d->size = 0x4000;
	d->used = 1;
	return d;
}

// Address: 0x00143380
// Status: matching
// Driver vtable slot 3 (Destroy): clears the object.
void mwlDmyFree(RNADMY *d)
{
	memset(d, 0, sizeof(RNADMY));
	d->used = 0;
}

// Address: 0x001433A0
// Status: matching
// Driver vtable slot 4: latches the play position in samples (the clock converted to
// 44100 Hz; in state 1 the frozen value of stopPos).
void mwDmyPlay(RNADMY *d)
{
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
// Driver vtable slot 5: records the start position in samples from the clock.
void mwDmyStop(RNADMY *d)
{
	Uint32 t = 0;
	if (mwg_dmy_tmr_func != 0)
		t = mwg_dmy_tmr_func();
	d->stopPos = (Sint32)((double)t * 0.0441);
}

// Address: 0x00143430
// Status: matching
// Driver vtable slot 6: buffer size in bytes.
Sint32 mwDmyGetBufSize(void)
{
	return 0x4000;
}

// Address: 0x00143440
// Status: matching
// Driver vtable slot 8: write position; returns the offset in the ring buffer of
// the samples played since the latched position.
Uint32 mwDmyGetPlayPos(RNADMY *d)
{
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
// Driver vtable slot 9: sets the sampling rate.
void mwDmySetSfreq(RNADMY *d, Sint32 freq)
{
	d->freq = freq;
}

// Address: 0x001434A0
// Status: matching
// Driver vtable slot 12.
Sint32 mwDmyGetBitPerSmpl(void)
{
	return 16;
}

// Address: 0x001434B0
// Status: matching
Sint32 mwDmyGetTrnsStat(void)
{
	return 1;
}

// Address: 0x001434C0
// Status: matching
Sint32 mwDmyAdjstBufPause(RNADMY *d)
{
	d->paused = 1;
	return 0;
}

extern void ADXPD_GetStat();
extern void mwDsGetExPrm();
static void cri_nop(void) { }
static Sint32 cri_return0(void) { return 0; }
/* The lock interface of the dummy library (slots 3 to 5); mwRnaSetupSnd takes it. */
// Address: 0x0022DD20
// Layout: stand-in (a table of void pointers cast from functions where the lock interface struct belongs)
void *mwg_dmylib_vtbl[6] = {
	0, 0, 0, (void *)mwDmyInit,
	(void *)mwDmyFinish, (void *)mwlDmyAlloc
};

// Address: 0x0022DD38
// Layout: stand-in (a table of void pointers cast from functions where the driver's vtable struct belongs)
void *mwg_dmy_vtbl[24] = {
	0, 0, 0, (void *)mwlDmyFree,
	(void *)mwDmyPlay, (void *)mwDmyStop, (void *)mwDmyGetBufSize, (void *)cri_nop,
	(void *)mwDmyGetPlayPos, (void *)mwDmySetSfreq, (void *)ADXPD_GetStat, (void *)cri_nop,
	(void *)mwDmyGetBitPerSmpl, (void *)cri_nop, (void *)cri_return0, (void *)cri_nop,
	(void *)cri_return0, (void *)cri_nop, (void *)mwDsGetExPrm, (void *)cri_nop,
	(void *)cri_nop, (void *)mwDmyGetTrnsStat, (void *)mwDmyAdjstBufPause, (void *)cri_return0
};
