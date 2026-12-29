// CompileFlags: /O2 /Gy
/* CRI ADX's talk (ADXT), the playback API: adx_tlk.obj of the CRI ADX library. The functions follow the object's
   order. The game's revision checks no parameters, which SDK 1.13's does. */
#include "cri_ext.h"
extern void *LSC_Create(SJ sjf);

extern ADXRNA ADXRNA_Create(SJ *sjo, Sint32 maxnch);

extern void ADXSJD_SetInSj(ADXSJD sjd, SJ sj);
extern void ADXSJD_Start(ADXSJD sjd);
extern void ADXSJD_Stop(ADXSJD sjd);
extern void ADXSTM_SetBufSize(ADXSTM stm, Sint32 minlen, Sint32 maxlen);
extern void ADXSTM_Stop(ADXSTM stm);
extern void ADXSTM_SetEos(ADXSTM stm, Sint32 n);
extern void ADXSTM_Start(ADXSTM stm);
extern void ADXSTM_Close(ADXSTM stm);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void ADXRNA_Stop(ADXRNA rna);
extern void ADXRNA_SetTransSw(ADXRNA rna, Sint32 n);
extern void ADXRNA_SetPlaySw(ADXRNA rna, Sint32 n);
extern void ADXRNA_GetTime(ADXRNA rna, Sint32 *ncount, Sint32 *tscale);
extern void ADXRNA_SetOutVol(ADXRNA rna, Sint32 vol);
extern void LSC_Stop(void *lsc);
extern Sint32 ADXSJD_GetSfreq(ADXSJD sjd);
extern Sint32 ADXSJD_GetNumChan(ADXSJD sjd);
extern Sint32 ADXSJD_GetOutBps(ADXSJD sjd);
extern Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd);
extern void mwRnaAdjustBuf(ADXRNA rna);
extern void cvFsExecServer(void);
extern void ADXSJD_ExecServer(void);
extern void ADXF_ExecServer(void);
extern void ADXSTM_ExecServer(void);
extern void ADXT_ExecHndl(ADXT adxt);
extern void ADXRNA_ExecServer(void);
extern void LSC_ExecServer(void);

extern ADX_TALK adxt_obj[16];
extern Sint32 adxt_time_mode;
extern Sint32 adxt_time_adjust_cnt;
extern Sint32 adxt_svrcnt;
extern Sint32 adxt_svrcnt_rna;
extern Sint32 adxt_svrcnt_adxf;
extern Sint32 adxt_svrcnt_adxstm;
extern Uint32 adxt_vsync_cnt;

// Address: 0x0027DBA0
float adxt_diff_av;

// Address: 0x0027DBA4
void (*ahxdetachfunc)(ADXT adxt);

// Address: 0x0027DBA8
Sint32 adxt_time_unit;

extern Sint32 ADXRNA_DiscardData(ADXRNA rna, Sint32 nsmpl);
extern Sint32 ADXRNA_GetNumData(ADXRNA rna);
extern Sint32 ADXB_GetLpStartOfst(ADXSJD sjd);
extern void ADXSJD_EntryFltFunc(ADXSJD sjd, void (*func)(), void *obj);
extern Sint32 mwRnaGetPitch(ADXRNA rna, Sint32 *transps, Sint32 *detune);

// Address: 0x0013A570
// Status: matching
void adxt_start_sj(ADXT adxt, SJ sj)
{
	Sint32 i;
	for (i = 0; i < adxt->maxnch; i++)
		adxt->sjo[i]->vtbl->Reset(adxt->sjo[i]);
	ADXSJD_SetInSj(adxt->sjd, sj);
	adxt->sji = sj;
	ADXSJD_Start(adxt->sjd);
	adxt->lpcnt = 0;
	adxt->pstready_flag = 0;
	adxt->tvofst = 0;
	adxt->decofst = 0;
	adxt->stat = 1;
	adxt->lesct = 0x7fffffff;
	adxt->trpnsmpl = -1;
	adxt->svcnt = adxt_vsync_cnt;
}

// Address: 0x0013A600
// Status: matching
void adxt_start_stm(ADXT adxt)
{
	ADXSTM_SetBufSize(adxt->stm, adxt->minsct << 11, adxt->maxsct << 11);
	ADXSTM_SetEos(adxt->stm, 25);
	ADXSTM_Start(adxt->stm);
	adxt_start_sj(adxt, adxt->sjf);
	adxt->pmode = 0;
}

// Address: 0x0013A650
// Status: matching
void ADXT_StopWithoutLsc(ADXT adxt)
{
	ADXCRS_Lock();
	ADXRNA_Stop(adxt->rna);
	ADXRNA_SetTransSw(adxt->rna, 0);
	ADXRNA_SetPlaySw(adxt->rna, 0);
	ADXSJD_Stop(adxt->sjd);
	if (adxt->pmode == 2 && adxt->sji != 0)
		adxt->sji->vtbl->Destroy(adxt->sji);
	adxt->sji = 0;
	adxt->stat = 0;
	ADXCRS_Unlock();
}

// Address: 0x0013A6B0
// Status: matching
// Symbol: _ADXT_Stop
void ADXT_Stop(ADXT adxt)
{
	if (adxt->stm != 0) {
		ADXSTM_Stop(adxt->stm);
		ADXSTM_Close(adxt->stm);
		if (adxt->sji != 0)
			adxt->sji->vtbl->Reset(adxt->sji);
		adxt->stm = 0;
	}
	if (adxt->pmode == 4) {
		LSC_Stop(adxt->lsc);
		if (adxt->sji != 0)
			adxt->sji->vtbl->Reset(adxt->sji);
	}
	ADXT_StopWithoutLsc(adxt);
}

// The linker folds it into ADXSTM_GetStat.
Sint32 ADXT_GetStat(ADXT adxt)
{
	return adxt->stat;
}

// Address: 0x0013A720
// Status: matching
void ADXT_GetTimeSfreq(ADXT adxt, Sint32 *ncount, Sint32 *tscale)
{
	Sint8 stat = adxt->stat;
	if (stat == 3 || stat == 4) {
		ADXRNA_GetTime(adxt->rna, ncount, tscale);
	} else if (stat == 5) {
		*ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
		*tscale = ADXSJD_GetSfreq(adxt->sjd);
		*ncount = (16 / ADXSJD_GetOutBps(adxt->sjd)) * *ncount;
	} else {
		*ncount = 0;
		*tscale = 1;
	}
	*ncount += adxt->time_ofst;
}

// Address: 0x0013A7D0
// Status: matching
// Symbol: _ADXT_GetTime
void ADXT_GetTime(ADXT adxt, Sint32 *ncount, Sint32 *tscale)
{
	Sint32 n, s;
	Sint8 stat;
	if (adxt_time_mode == 0) {
		ADXT_GetTimeSfreq(adxt, ncount, tscale);
		return;
	}
	adxt_diff_av = 0;
	stat = adxt->stat;
	if (stat == 3 || stat == 4) {
		if (adxt->pause_flag == 0)
			*ncount = (adxt_vsync_cnt - adxt->svcnt) * 100 + adxt->tvofst;
		else
			*ncount = adxt->tvofst;
		ADXT_GetTimeSfreq(adxt, &n, &s);
		adxt_diff_av = ((float)n / s - (float)*ncount / adxt_time_unit) * 1000.0f;
		if (adxt_diff_av > 60.0f || adxt_diff_av < -60.0f) {
			ADXRNA_GetTime(adxt->rna, &n, &s);
			adxt->tvofst = (Sint32)((double)n / s * adxt_time_unit);
			adxt->svcnt = adxt_vsync_cnt;
		}
	} else if (stat == 5) {
		n = ADXSJD_GetTotalNumSmpl(adxt->sjd);
		s = ADXSJD_GetSfreq(adxt->sjd);
		n = (16 / ADXSJD_GetOutBps(adxt->sjd)) * n;
		*ncount = (Sint32)((double)n / s * adxt_time_unit);
		*ncount = adxt->tvofst + *ncount + 1;
	} else {
		*ncount = 0;
	}
	*ncount += adxt->time_ofst;
	*tscale = adxt_time_unit;
}

// Address: 0x0013A960
// Status: matching
Sint32 ADXT_GetNumChan(ADXT adxt)
{
	if (adxt->stat >= 2)
		return ADXSJD_GetNumChan(adxt->sjd);
	return 0;
}

// Address: 0x0013A980
// Status: matching
void ADXT_SetOutVol(ADXT adxt, Sint32 vol)
{
	adxt->outvol = (Sint16)vol;
	ADXRNA_SetOutVol(adxt->rna, vol);
}

// Address: 0x0013A9A0
// Status: matching
Sint32 ADXT_GetNumSmplObuf(ADXT adxt, Sint32 chno)
{
	SJ sj = adxt->sjo[chno];
	if (sj != 0)
		return sj->vtbl->GetNumData(sj, 1) / 2;
	return 0;
}

// Address: 0x0013A9D0
// Status: matching
void ADXT_SetAutoRcvr(ADXT adxt, Sint32 rmode)
{
	adxt->autorcvr = (Sint8)rmode;
}

// Address: 0x0013A9E0
// Status: matching
void ADXT_ExecServer(void)
{
	Sint32 i;
	cvFsExecServer();
	ADXSJD_ExecServer();
	adxt_svrcnt = 0;
	ADXF_ExecServer();
	adxt_svrcnt_rna = 0;
	ADXSTM_ExecServer();
	adxt_svrcnt_adxf = 0;
	for (i = 0; i < 16; i++) {
		if (adxt_obj[i].used == 1)
			ADXT_ExecHndl(&adxt_obj[i]);
	}
	ADXRNA_ExecServer();
	LSC_ExecServer();
	adxt_svrcnt_adxstm = 0;
	adxt_time_adjust_cnt = 0;
}

// Address: 0x0013AA50
// Status: matching
Sint32 ADXT_GetErrCode(ADXT adxt)
{
	return adxt->ercode;
}

// Address: 0x0013AA60
// Status: matching
void ADXT_SetLpFlg(ADXT adxt, Sint32 flg)
{
	adxt->lpflg = (Sint8)flg;
}

// Address: 0x0013AA70
// Status: matching
void ADXT_SetWaitPlayStart(ADXT adxt, Sint32 flg)
{
	adxt->pstwait_flag = (Sint8)flg;
}

// Address: 0x0013AA80
// Status: matching
void ADXT_Pause(ADXT adxt, Sint32 sw)
{
	Sint32 n, s;
	Sint32 save;
	Sint32 stat = adxt->stat;
	if (sw == adxt->pause_flag)
		return;
	ADXCRS_Lock();
	adxt->pause_flag = (Sint8)sw;
	if (stat == 3 || stat == 4) {
		if (sw == 1) {
			ADXRNA_SetPlaySw(adxt->rna, 0);
			mwRnaAdjustBuf(adxt->rna);
			save = adxt_time_mode;
			adxt_time_mode = 0;
			ADXT_GetTime(adxt, &n, &s);
			adxt_time_mode = save;
			adxt->tvofst = (Sint32)((double)n / s * adxt_time_unit);
		} else {
			ADXRNA_SetPlaySw(adxt->rna, 1);
			save = adxt_time_mode;
			adxt_time_mode = 0;
			ADXT_GetTime(adxt, &n, &s);
			adxt_time_mode = save;
			adxt->tvofst = (Sint32)((double)n / s * adxt_time_unit);
			adxt->svcnt = adxt_vsync_cnt;
		}
	}
	ADXCRS_Unlock();
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 ADXT_DiscardSmpl(ADXT adxt, Sint32 nsmpl)
{
	Sint32 ncount, tscale;
	Sint32 mode;
	Sint32 ret;
	if (adxt->pause_flag == 0)
		return 0;
	ret = ADXRNA_DiscardData(adxt->rna, nsmpl);
	ADXT_ExecServer();
	mode = adxt_time_mode;
	adxt_time_mode = 0;
	ADXT_GetTime(adxt, &ncount, &tscale);
	adxt_time_mode = mode;
	adxt->tvofst = (Sint32)((float)ncount / tscale * adxt_time_unit);
	adxt->svcnt = adxt_vsync_cnt;
	return ret;
}

// Address: 0x0013AB80
// Status: matching
void ADXT_Destroy(ADXT adxt)
{
	Sint32 i;
	if (adxt == 0)
		return;
	if (ahxdetachfunc != 0)
		ahxdetachfunc(adxt);
	if (adxt->used == 1)
		ADXT_Stop(adxt);
	if (adxt->rna != 0)
		ADXRNA_Destroy(adxt->rna);
	if (adxt->sjd != 0)
		ADXSJD_Destroy(adxt->sjd);
	if (adxt->stm != 0)
		ADXSTM_Close(adxt->stm);
	if (adxt->lsc != 0)
		LSC_Destroy(adxt->lsc);
	ADXCRS_Lock();
	if (adxt->sjf != 0)
		adxt->sjf->vtbl->Destroy(adxt->sjf);
	for (i = 0; i < adxt->maxnch; i++) {
		if (adxt->sjo[i] != 0)
			adxt->sjo[i]->vtbl->Destroy(adxt->sjo[i]);
		if (adxt->ampsji[i] != 0)
			adxt->ampsji[i]->vtbl->Destroy(adxt->ampsji[i]);
		if (adxt->ampsjo[i] != 0)
			adxt->ampsjo[i]->vtbl->Destroy(adxt->ampsjo[i]);
	}
	if (adxt->amp != 0)
		ADXAMP_Destroy(adxt->amp);
	memset(adxt, 0, sizeof(ADX_TALK));
	adxt->used = 0;
	ADXCRS_Unlock();
}

// Not in the image: unused, dropped by /OPT:REF.
void ADXT_GetTimeSfreq2(ADXT adxt, Sint32 *ncount, Sint32 *tscale)
{
	Sint32 n;
	if (adxt->stat == 3 || adxt->stat == 4) {
		*tscale = ADXSJD_GetSfreq(adxt->sjd);
		n = adxt->decofst + ADXB_GetLpStartOfst(adxt->sjd) - ADXRNA_GetNumData(adxt->rna) - ADXT_GetNumSmplObuf(adxt, 0);
		*ncount = n;
	} else if (adxt->stat == 5) {
		*ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
		*tscale = ADXSJD_GetSfreq(adxt->sjd);
		*ncount = 16 / ADXSJD_GetOutBps(adxt->sjd) * *ncount;
		*ncount += adxt->decofst;
	} else {
		*ncount = 0;
		*tscale = 1;
	}
	*ncount += adxt->time_ofst;
}

// Address: 0x0013AC80
// Status: matching
// The block size is a division and a multiplication; written as shifts VC7 folds them into an and.
ADXT ADXT_Create(Sint32 maxnch, void *work, Sint32 worksize)
{
	ADXT adxt;
	Sint32 i;
	Sint8 *wk;
	Sint32 remain;
	wk = (Sint8 *)(((Uint32)work + 63) & 0xffffffc0);
	remain = worksize - ((Sint32)wk - (Sint32)work);
	for (i = 0; i < 16; i++) {
		if (!adxt_obj[i].used)
			break;
	}
	if (i == 16)
		return 0;
	adxt = &adxt_obj[i];
	memset(adxt, 0, sizeof(ADX_TALK));
	adxt->maxnch = (Sint8)maxnch;
	adxt->obuf = (Sint16 *)wk;
	adxt->ibuf = wk + maxnch * 0x40c0;
	adxt->ibuflen = (Sint32)(((Uint32)(remain - maxnch * 0x40c0 - 0x24) / 2048) * 2048);
	adxt->ibufxlen = 0x24;
	adxt->obufsize = 0x2000;
	adxt->obufdist = 0x2060;
	adxt->sji = 0;
	adxt->sjf = SJRBF_Create(adxt->ibuf, adxt->ibuflen, 0x24);
	if (adxt->sjf == 0) {
		ADXT_Destroy(adxt);
		return 0;
	}
	for (i = 0; i < maxnch; i++) {
		adxt->sjo[i] = SJRBF_Create(adxt->obuf + adxt->obufdist * i, adxt->obufsize * 2,
		                            (adxt->obufdist - adxt->obufsize) * 2);
		if (adxt->sjo[i] == 0) {
			ADXT_Destroy(adxt);
			return 0;
		}
	}
	adxt->sjd = ADXSJD_Create(adxt->sjf, maxnch, adxt->sjo);
	if (adxt->sjd == 0) {
		ADXT_Destroy(adxt);
		return 0;
	}
	adxt->rna = ADXRNA_Create(adxt->sjo, maxnch);
	if (adxt->rna == 0) {
		ADXT_Destroy(adxt);
		return 0;
	}
	adxt->lsc = LSC_Create(adxt->sjf);
	if (adxt->lsc == 0) {
		ADXT_Destroy(adxt);
		return 0;
	}
	adxt->maxsct = (Sint16)(adxt->ibuflen / 2048);
	adxt->svrfreq = 60;
	adxt->minsct = (Sint16)(adxt->maxsct * 0.85);
	adxt->outvol = 0;
	for (i = 0; i < maxnch; i++)
		adxt->outpan[i] = -128;
	adxt->lpflg = 1;
	adxt->autorcvr = 1;
	adxt->lnkflg = 1;
	adxt->used = 1;
	adxt->trp = 0;
	adxt->wpos = 0;
	adxt->mofst = 0;
	adxt->ercode = 0;
	adxt->edecpos = 0;
	adxt->edeccnt = 0;
	adxt->eshrtcnt = 0;
	adxt->pause_flag = 0;
	adxt->time_ofst = 0;
	return adxt;
}

// Address: 0x0022DB10
Char8 adxt_obj_mark[] = "MARK:adxt_obj";

// Address: 0x0025ED30
Sint32 adxt_time_mode = 0;

// Address: 0x0025ED34
Sint32 adxt_tsvr_enter_cnt = 0;

// Address: 0x0025ED38
Sint32 adxt_time_adjust_cnt = 0;

// Address: 0x0025ED3C
Sint32 adxt_svrcnt = 0;

// Address: 0x0025ED40
Sint32 adxt_svrcnt_sjd = 0;

// Address: 0x0025ED44
Sint32 adxt_svrcnt_rna = 0;

// Address: 0x0025ED48
Sint32 adxt_svrcnt_adxf = 0;

// Address: 0x0025ED4C
Sint32 adxt_svrcnt_adxstm = 0;

// Address: 0x0025ED50
Sint32 adxt_svrcnt_hndl = 0;
