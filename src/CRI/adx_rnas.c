// CompileFlags: /O2 /Gy
/* CRI ADX's audio renderer (ADXRNA): adx_rnas.obj of the CRI ADX library. Every function hands its arguments on to
   the mwRna one of the same name. */
#include "cri_ext.h"

extern void mwRnaInit(void);
extern void mwRnaFinish(void);
extern ADXRNA mwRnaCreate(SJ *sjo, Sint32 maxnch);
extern void mwRnaDestroy(ADXRNA rna);
extern void mwRnaStop(ADXRNA rna);
extern void mwRnaSetTransSw(ADXRNA rna, Sint32 sw);
extern void mwRnaSetPlaySw(ADXRNA rna, Sint32 sw);
extern void mwRnaGetTime(ADXRNA rna, Sint32 *ncount, Sint32 *tscale);
extern Sint32 mwRnaGetNumData(ADXRNA rna);
extern void mwRnaExecServer(void);
extern void mwRnaSetNumChan(ADXRNA rna, Sint32 nch);
extern void mwRnaSetSfreq(ADXRNA rna, Sint32 sfreq);
extern void mwRnaSetOutVol(ADXRNA rna, Sint32 vol);
extern void mwRnaSetOutPan(ADXRNA rna, Sint32 ch, Sint32 pan);
extern void mwRnaSetBitPerSmpl(ADXRNA rna, Sint32 bps);
extern void mwRnaSetStmHdInfo(ADXRNA rna, void *hdinfo, Sint32 *ret);

extern void mwRnaStart(ADXRNA rna);
extern void mwRnaEntryErrFunc(void (*func)(), void *obj);
extern Sint32 mwRnaGetStat(ADXRNA rna);
extern void mwRnaSetStartSmpl(ADXRNA rna, Sint32 nsmpl);
extern Sint32 mwRnaGetSfreq(ADXRNA rna);
extern Sint32 mwRnaGetOutVol(ADXRNA rna);
extern Sint32 mwRnaGetOutPan(ADXRNA rna, Sint32 ch);
extern Sint32 mwRnaGetBitPerSmpl(ADXRNA rna);
extern Sint32 mwRnaDiscardData(ADXRNA rna, Sint32 nsmpl);

// Address: 0x0013C490
// Status: matching
void ADXRNA_Init(void)
{
	mwRnaInit();
}

// Address: 0x0013C4A0
// Status: matching
void ADXRNA_Finish(void)
{
	mwRnaFinish();
}

// Address: 0x0013C4B0
// Status: matching
ADXRNA ADXRNA_Create(SJ *sjo, Sint32 maxnch)
{
	return mwRnaCreate(sjo, maxnch);
}

// Address: 0x0013C4C0
// Status: matching
void ADXRNA_Destroy(ADXRNA rna)
{
	mwRnaStop(rna);
	mwRnaDestroy(rna);
}

// Address: 0x0013C4E0
// Status: matching
void ADXRNA_Stop(ADXRNA rna)
{
	mwRnaStop(rna);
}

// Address: 0x0013C4F0
// Status: matching
void ADXRNA_SetTransSw(ADXRNA rna, Sint32 sw)
{
	mwRnaSetTransSw(rna, sw);
}

// Address: 0x0013C500
// Status: matching
void ADXRNA_SetPlaySw(ADXRNA rna, Sint32 sw)
{
	mwRnaSetPlaySw(rna, sw);
}

// Address: 0x0013C510
// Status: matching
void ADXRNA_GetTime(ADXRNA rna, Sint32 *ncount, Sint32 *tscale)
{
	mwRnaGetTime(rna, ncount, tscale);
}

// Address: 0x0013C520
// Status: matching
Sint32 ADXRNA_GetNumData(ADXRNA rna)
{
	return mwRnaGetNumData(rna);
}

// Address: 0x0013C530
// Status: matching
Sint32 ADXRNA_GetNumRoom(ADXRNA rna)
{
	return 0x7fffffff;
}

// Address: 0x0013C540
// Status: matching
void ADXRNA_ExecServer(void)
{
	mwRnaExecServer();
}

// Address: 0x0013C550
// Status: matching
void ADXRNA_SetNumChan(ADXRNA rna, Sint32 nch)
{
	mwRnaSetNumChan(rna, nch);
}

// Address: 0x0013C560
// Status: matching
void ADXRNA_SetSfreq(ADXRNA rna, Sint32 sfreq)
{
	mwRnaSetSfreq(rna, sfreq);
}

// Address: 0x0013C570
// Status: matching
void ADXRNA_SetOutVol(ADXRNA rna, Sint32 vol)
{
	mwRnaSetOutVol(rna, vol);
}

// Address: 0x0013C580
// Status: matching
void ADXRNA_SetOutPan(ADXRNA rna, Sint32 ch, Sint32 pan)
{
	mwRnaSetOutPan(rna, ch, pan);
}

// Address: 0x0013C590
// Status: matching
void ADXRNA_SetBitPerSmpl(ADXRNA rna, Sint32 bps)
{
	mwRnaSetBitPerSmpl(rna, bps);
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 ADXRNA_DiscardData(ADXRNA rna, Sint32 nsmpl)
{
	return mwRnaDiscardData(rna, nsmpl);
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_rnas.obj).
void ADXRNA_ClearBuf(ADXRNA rna)
{
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_rnas.obj).
void ADXRNA_SetPcmType(ADXRNA rna, Sint32 type)
{
}

// The linker keeps one copy of the empty functions.
void ADXRNA_SetTotalNumSmpl(ADXRNA rna, Sint32 nsmpl)
{
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_rnas.obj).
void ADXRNA_SetWavFname(ADXRNA rna, Char8 *fname)
{
}

// Address: 0x0013C5A0
// Status: matching
Sint32 ADXRNA_SetStmHdInfo(ADXRNA rna, void *hdinfo)
{
	Sint32 ret;
	mwRnaSetStmHdInfo(rna, hdinfo, &ret);
	return ret;
}
