// CompileFlags: /O2 /Gy
// LinkBefore: CRI/adx_mwin.c
/* CRI ADX talk's linked playback (adx_lsc.obj of the CRI ADX library). The link keeps only its .bss, the file
   name of ADXT_EntryAfs. */
#include "cri_ext.h"

extern Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, Char8 *fname, void **dir, Sint32 *ofst, Sint32 *fnsct);
extern Sint32 LSC_EntryFileRange(void *lsc, const char *fname, void *dir, Sint32 ofst, Sint32 nsct);
extern void ADXERR_ItoA2(Sint32 a, Sint32 b, char *buf, Sint32 size);

extern void ADXT_StopWithoutLsc(ADXT adxt);
extern void adxt_start_sj(ADXT adxt, SJ sj);
extern void LSC_SetFlowLimit(void *lsc, Sint32 limit);
extern void LSC_Start(void *lsc);
extern Sint32 LSC_EntryFname(void *lsc, const char *fname);

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_lsc.obj).
void ADXT_EntryAfs(ADXT adxt, Sint32 patid, Sint32 fid)
{
	static Char8 fname[288] = {0};
	void *lsc = adxt->lsc;
	Char8 msg[16];
	void *dir;
	Sint32 ofst, fnsct;
	if (ADXF_GetFnameRangeEx(patid, fid, fname, &dir, &ofst, &fnsct) == 0) {
		LSC_EntryFileRange(lsc, fname, dir, ofst, fnsct);
		return;
	}
	ADXERR_ItoA2(patid, fid, msg, 16);
	ADXERR_CallErrFunc2("E0071301 ADXT_EntryAfs: can't entry ", msg);
}

// Not in the image: unused, dropped by /OPT:REF.
void ADXT_StartSeamless(ADXT adxt)
{
	void *lsc = adxt->lsc;
	ADXT_StopWithoutLsc(adxt);
	ADXCRS_Lock();
	adxt_start_sj(adxt, adxt->sjf);
	adxt->sji->vtbl->Reset(adxt->sji);
	adxt->pmode = 4;
	LSC_SetFlowLimit(lsc, adxt->minsct * 2048);
	ADXCRS_Unlock();
	LSC_Start(lsc);
	adxt->lnkflg = 1;
}
