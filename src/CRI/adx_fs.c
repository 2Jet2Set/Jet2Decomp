// CompileFlags: /O2 /Gy
/* CRI ADX's file system layer (ADXF): adx_fs.obj of the CRI ADX library. The history of its commands is a ring of
   256 entries of 16 bytes at adxf_hstry_no; adxf_cmd_ncall counts the calls of each command. */
#include "cri_adxf.h"

extern char *strncpy(char *, const char *, unsigned int);
extern void ADXF_Ocbi(Sint8 *buf, Sint32 bsize);
extern Sint32 ADXSTM_GetStat(ADXSTM stm);
extern void ADXSTM_Stop(ADXSTM stm);
extern void ADXSTM_GetCurOfst(ADXSTM stm, Sint32 *nbyte);
extern void ADXSTM_Close(ADXSTM stm);

extern ADXSTM ADXSTM_OpenFnameEx(const char *fname, SJ sj);
extern ADXSTM ADXSTM_OpenFileRangeEx(const char *fname, void *dir, Sint32 ofst, Sint32 nsct, SJ sj);
extern Sint32 ADXB_GetSfreq(ADXSTM stm);
extern ADXF adxf_ldptnw_hn;
extern Sint32 adxf_ldptnw_ptid;
extern Sint32 adxf_flno;
extern Sint32 adxf_ldpt_rdsct;

// Address: 0x0013D4E0
// Status: matching
void adxf_SetCmdHstry(Sint32 cmdid, Sint32 fg, Sint32 prm0, Sint32 prm1, Sint32 prm2)
{
	Sint32 no = adxf_hstry_no % 256;
	ADXF_CMD_HSTRY *hstry = &adxf_cmd_hstry[no];
	if (fg == 0)
		adxf_cmd_ncall[cmdid]++;
	hstry->cmdid = cmdid;
	hstry->fg = fg;
	hstry->ncall = adxf_cmd_ncall[cmdid];
	hstry->prm[0] = prm0;
	hstry->prm[1] = prm1;
	hstry->prm[2] = prm2;
	adxf_hstry_no = no + 1;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 adxf_ChkPrmPt(Sint32 ptid, void *ptinfo)
{
	if (ptid < 0 || ptid >= 256) {
		ADXERR_CallErrFunc1("E9040801:partition ID is range outside.(adxf_ChkPrmPt)");
		return -3;
	}
	if (ptinfo == 0) {
		ADXERR_CallErrFunc1("E9040802:'ptinfo' is NULL.(adxf_ChkPrmPt)");
		return -3;
	}
	return 0;
}

// Not in the image: unused, dropped by /OPT:REF.
ADXF adxf_CreateAdxFs(void)
{
	ADXF adxf = 0;
	Sint32 i;
	for (i = 0; i < 16; i++) {
		if (adxf_obj[i].used == 0) {
			adxf = &adxf_obj[i];
			break;
		}
	}
	if (adxf == 0)
		return 0;
	adxf->stat = 1;
	adxf->stm = 0;
	adxf->rdstpos = 0;
	adxf->rqsct = 0;
	adxf->rdsct = 0;
	adxf->rqrdsct = 0x200;
	adxf->sjflag = 0;
	adxf->sj = 0;
	adxf->stopnw_flg = 0;
	adxf->used = 1;
	return adxf;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 adxf_SetFileInfoEx(ADXF adxf, const char *fname, void *dir)
{
	ADXSTM stm;
	Sint32 fsize;
	if (fname == 0) {
		ADXERR_CallErrFunc1("E9081901:illigal parameter fname=null.(ADXF_Open)");
		return -1;
	}
	stm = ADXSTM_OpenFnameEx(fname, 0);
	if (stm == 0) {
		ADXERR_CallErrFunc1("E0110901:can't open file.(ADXF_Open)");
		return -1;
	}
	adxf->stm = stm;
	fsize = ADXB_GetSfreq(stm);
	adxf->fnsct = fsize / 2048;
	if (fsize % 2048 > 0)
		adxf->fnsct++;
	adxf->fsize = fsize;
	return 0;
}

// Address: 0x0013D550
// Status: matching
void adxf_CloseSjStm(ADXF adxf)
{
	if (adxf->sj != 0 && adxf->sjflag == 0) {
		if (adxf_ocbi_fg == 1)
			ADXF_Ocbi(adxf->buf, adxf->bsize);
		adxf->sj->vtbl->Destroy(adxf->sj);
		adxf->sj = 0;
	}
}

// Address: 0x0013D5A0
// Status: matching
Sint32 ADXF_Stop(ADXF adxf)
{
	Sint32 nbyte;
	adxf_SetCmdHstry(5, 0, (Sint32)adxf, -1, -1);
	if (adxf == 0) {
		ADXERR_CallErrFunc1("E9040822:'adxf' is NULL.(ADXF_Stop)");
		return -3;
	}
	if (adxf->stat == 1)
		return adxf->skpos;
	if (adxf->stat == 3) {
		adxf->stat = 1;
		return adxf->skpos;
	}
	if (adxf->stm == 0) {
		ADXERR_CallErrFunc1("E9040823:'adxf->stm' is NULL.(ADXF_Stop)");
		return -1;
	}
	ADXSTM_Stop(adxf->stm);
	ADXCRS_Lock();
	ADXSTM_GetCurOfst(adxf->stm, &nbyte);
	adxf->rdsct = nbyte;
	adxf_CloseSjStm(adxf);
	adxf->stat = 1;
	ADXCRS_Unlock();
	adxf_SetCmdHstry(5, 1, (Sint32)adxf, -1, -1);
	return adxf->skpos;
}

void adxf_ExecOne(ADXF adxf)
{
	Sint32 nbyte;
	if (adxf->stat == 2) {
		adxf->stat = ADXSTM_GetStat(adxf->stm);
		ADXSTM_GetCurOfst(adxf->stm, &nbyte);
		adxf->rdsct = nbyte;
		if (adxf->stat == 3 || adxf->stat == 4) {
			adxf->skpos += nbyte;
			adxf_CloseSjStm(adxf);
		}
	}
}

// Address: 0x0013D690
// Status: matching
void ADXF_ExecServer(void)
{
	Sint32 i;
	ADXCRS_Lock();
	for (i = 0; i < 16; i++) {
		if (adxf_obj[i].used == 1)
			adxf_ExecOne(&adxf_obj[i]);
	}
	ADXCRS_Unlock();
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 ADXF_Seek(ADXF adxf, Sint32 pos, Sint32 type)
{
	adxf_SetCmdHstry(6, 0, (Sint32)adxf, pos, type);
	if (adxf == 0) {
		ADXERR_CallErrFunc1("E9040825:'adxf' is NULL.(ADXF_Seek)");
		return -3;
	}
	if (adxf->stat == 2)
		ADXF_Stop(adxf);
	if (type == 0)
		adxf->skpos = pos;
	else if (type == 1)
		adxf->skpos = adxf->skpos + pos;
	else if (type == 2)
		adxf->skpos = adxf->fnsct + pos;
	else {
		ADXERR_CallErrFunc1("E9040826:'type' is illigal.(ADXF_Seek)");
		return -3;
	}
	if (adxf->skpos < 0)
		adxf->skpos = 0;
	else if (adxf->skpos > adxf->fnsct)
		adxf->skpos = adxf->fnsct;
	adxf_SetCmdHstry(6, 1, (Sint32)adxf, pos, type);
	return adxf->skpos;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_fs.obj).
Sint32 adxf_ChkPrmGfr(Sint32 ptid, Sint32 flid)
{
	if (ptid < 0 || ptid >= 256 || adxf_ptinfo[ptid] == 0) {
		ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
		return -3;
	}
	if (flid < 0 || flid >= adxf_ptinfo[ptid]->nfile) {
		ADXERR_CallErrFunc1("E9040828:'flid' is range outside.");
		return -3;
	}
	return 0;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_fs.obj).
Sint32 ADXF_GetFnameRangeEx(Sint32 ptid, Sint32 flid, Char8 *fname, void **dir, Sint32 *ofst, Sint32 *fnsct)
{
	ADXF_PTINFO *pt;
	Sint32 i;
	Sint32 pos;
	Sint32 err = adxf_ChkPrmGfr(ptid, flid);
	if (err < 0) {
		*dir = 0;
		*ofst = -1;
		*fnsct = -1;
		return err;
	}
	pt = adxf_ptinfo[ptid];
	pos = pt->top;
	for (i = 0; i < flid; i++)
		pos += pt->nsct[i];
	*fnsct = pt->nsct[flid];
	strncpy(fname, pt->fname, ADXF_FNAME_MAX);
	*dir = pt->curdir;
	*ofst = pt->ofst + pos;
	return err;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 adxf_SetAfsFileInfo(ADXF adxf, Sint32 ptid, Sint32 flid)
{
	Char8 fname[ADXF_FNAME_MAX];
	void *dir;
	Sint32 ofst;
	Sint32 fnsct;
	if (ADXF_GetFnameRangeEx(ptid, flid, fname, &dir, &ofst, &fnsct) < 0)
		return -3;
	adxf->ofst = ofst;
	adxf->stm = ADXSTM_OpenFileRangeEx(fname, dir, ofst, fnsct, 0);
	if (adxf->stm == 0) {
		ADXERR_CallErrFunc1("E0110902:can't open file.(ADXF_OpenAfs)");
		return -1;
	}
	adxf->fnsct = fnsct;
	adxf->fsize = fnsct * 2048;
	return 0;
}

// Address: 0x0013D740
// Status: matching
void ADXF_Close(ADXF adxf)
{
	adxf_SetCmdHstry(3, 0, (Sint32)adxf, -1, -1);
	if (adxf == 0)
		return;
	if (adxf->stat == 2)
		ADXF_Stop(adxf);
	if (adxf->stm != 0)
		ADXSTM_Close(adxf->stm);
	memset(adxf, 0, sizeof(ADX_FS));
	adxf_SetCmdHstry(3, 1, (Sint32)adxf, -1, -1);
}

// Address: 0x0013D810
// Status: matching
void ADXF_CloseAll(void)
{
	Sint32 i;
	for (i = 0; i < 16; i++) {
		if (adxf_obj[i].used == 1)
			ADXF_Close(&adxf_obj[i]);
	}
}

// Not in the image: unused, dropped by /OPT:REF.
void adxf_CloseLdptnwHn(void)
{
	ADXF_Close(adxf_ldptnw_hn);
	adxf_ldptnw_hn = 0;
	adxf_ldptnw_ptid = -1;
	adxf_flno = 0;
	adxf_ldpt_rdsct = 0;
}

// Not in the image: unused, dropped by /OPT:REF.
void ADXF_StopPtLd(void)
{
	if (adxf_ldptnw_hn == 0 || adxf_ldptnw_ptid < 0)
		return;
	if (adxf_ldptnw_hn->stat != 1)
		ADXF_Stop(adxf_ldptnw_hn);
	adxf_CloseLdptnwHn();
}

// Not in the image: unused, dropped by /OPT:REF.
ADXF ADXF_Open(const char *fname, void *dir)
{
	ADXF adxf;
	adxf_SetCmdHstry(1, 0, (Sint32)fname, (Sint32)dir, -1);
	ADXCRS_Lock();
	adxf = adxf_CreateAdxFs();
	if (adxf != 0 && adxf_SetFileInfoEx(adxf, fname, dir) < 0) {
		ADXF_Close(adxf);
		adxf = 0;
	}
	ADXCRS_Unlock();
	adxf_SetCmdHstry(1, 1, (Sint32)fname, (Sint32)dir, -1);
	return adxf;
}

// Not in the image: unused, dropped by /OPT:REF.
ADXF ADXF_OpenAfs(Sint32 ptid, Sint32 flid)
{
	ADXF adxf;
	adxf_SetCmdHstry(2, 0, ptid, flid, -1);
	ADXCRS_Lock();
	adxf = adxf_CreateAdxFs();
	if (adxf != 0 && adxf_SetAfsFileInfo(adxf, ptid, flid) < 0) {
		ADXF_Close(adxf);
		adxf = 0;
	}
	ADXCRS_Unlock();
	adxf_SetCmdHstry(2, 1, ptid, flid, -1);
	return adxf;
}

// Address: 0x0025F028
Sint8 *adxf_ldpt_buf = 0;

// Address: 0x0025F02C
Sint32 adxf_ldpt_rdsct = 0;

// Address: 0x0025F030
Sint32 adxf_tcnt[10] = {0};

// Address: 0x0025F058
Sint32 adxf_chkp_tcnt[10] = {0};

// Address: 0x0025F080
Uint8 adxf_ldpt_work[0x2080] = {0};
