// CompileFlags: /O2 /Gy
/* CRI ADX talk's start functions: adx_tlk2.obj of the CRI ADX library. Its version pointer and string open its
   read-only data, behind adx_tlk's constants and ahead of the start's message. */
#include "cri_ext.h"

extern void ADXT_Stop(ADXT adxt);
extern void adxt_start_stm(ADXT adxt);
extern ADXSTM ADXSTM_OpenFnameEx(Char8 *fname, SJ sj);
extern ADXSTM ADXSTM_OpenFileRangeExRt(Char8 *fname, void *dir, Sint32 ofst, Sint32 nsct, SJ sj);
extern Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, Char8 *fname, void **dir, Sint32 *ofst, Sint32 *fnsct);
extern void ADXERR_ItoA2(Sint32 a, Sint32 b, char *buf, Sint32 size);

static const char *const volatile adxt_build = "\nADXT/XB Ver.7.49 Build:Dec 10 2001 17:51:33\n";

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_tlk2.obj).
void ADXT_StartAfs(ADXT adxt, Sint32 patid, Sint32 fid)
{
	static Char8 fname[256] = {0};
	Char8 msg[16];
	void *dir;
	Sint32 ofst, fnsct;
	ADXT_Stop(adxt);
	ADXCRS_Lock();
	if (ADXF_GetFnameRangeEx(patid, fid, fname, &dir, &ofst, &fnsct) == 0) {
		adxt->stm = ADXSTM_OpenFileRangeExRt(fname, dir, ofst, fnsct, adxt->sjf);
		if (adxt->stm == 0) {
			ADXCRS_Unlock();
			ADXERR_ItoA2(patid, fid, msg, 16);
			ADXERR_CallErrFunc2("E8101202 ADXT_StartAfs: can't open ", msg);
			return;
		}
		adxt_start_stm(adxt);
		adxt->pmode = 1;
		adxt->lnkflg = 0;
	}
	ADXCRS_Unlock();
}

// Address: 0x0013AEB0
// Status: matching
// Stops the talk, opens the file by name on the talk's input joint and, when that works,
// prepares the stream and clears the linked-playback flag. The version string pointer is read
// (and dropped) at entry, as in the other CRI objects.
void ADXT_StartFname(ADXT adxt, Char8 *fname)
{
	(void)adxt_build;
	ADXT_Stop(adxt);
	ADXCRS_Lock();
	adxt->stm = ADXSTM_OpenFnameEx(fname, adxt->sjf);
	if (adxt->stm == 0) {
		ADXCRS_Unlock();
		ADXERR_CallErrFunc2("E8101205 ADXT_StartFname: can't open ", fname);
		ADXCRS_Unlock();
		return;
	}
	adxt_start_stm(adxt);
	adxt->lnkflg = 0;
	ADXCRS_Unlock();
}
