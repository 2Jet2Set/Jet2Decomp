// CompileFlags: /O2 /Gy
/* CRI ADX's stream controller (ADXSTM): adx_stmc.obj of the CRI ADX library. A stream is a 0x40 byte slot of a
   table and reads a file through cvFs into an SJ. */
#include "fold_adx_stmc.h"
#include "cri_ext.h"

typedef struct {
	Sint8 used;
	Sint8 stat;
	Sint8 busy;
	Sint8 rtryCnt;
	SJ sj;
	void *fh;
	Sint32 startPos;
	Sint32 base;
	Sint32 size;
	Sint32 bufMax;
	Sint32 bufMin;
	Sint32 reqSct;
	SJCK chunk;
	Sint32 maxReqSct;
	Sint32 eosSct;
	Sint32 readBytes;
	void (*eosFunc)(void *obj);
	void *eosObj;
} ADX_STM;

extern Sint32 adxstmf_rtim_ofst;
extern Sint32 adxstmf_rtim_num;

extern Sint32 cvFsSeek(void *fh, Sint32 off, Sint32 mode);
extern Sint32 cvFsTell(void *fh);
extern void cvFsStopTr(void *fh);
extern void cvFsClose(void *fh);
extern void *cvFsOpen(const char *path, void *dir, Sint32 rw);
extern Sint32 cvFsGetFileSize(const char *path);

// Address: 0x0027BD20
ADX_STM adxstmf_obj[40];

extern Sint32 adxstmf_nrml_ofst;
extern Sint32 adxstmf_nrml_num;
extern Sint32 cvFsGetStat(void *fh);
extern Sint32 cvFsGetFileSizeByHndl(void *fh);

// Address: 0x0013BE70
// Status: matching
Sint32 ADXSTM_Init(void)
{
	memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
	return 1;
}

// Address: 0x0013BE90
// Status: matching
void ADXSTM_Finish(void)
{
	cvFsFinish();
}

void ADXSTMF_SetupHandleMember(ADX_STM *stm, void *fh, Sint32 ofst, Sint32 size, SJ sj)
{
	stm->sj = sj;
	stm->fh = fh;
	stm->base = ofst;
	stm->size = size;
	stm->eosSct = (stm->size + 0x7ff) / 2048;
	stm->stat = 1;
	stm->busy = 0;
	stm->startPos = 0;
	stm->maxReqSct = 0x200;
	stm->used = 1;
}

// Address: 0x0013BEA0
// Status: matching
ADX_STM *ADXSTMF_CreateCvfsRt(void *fh, Sint32 ofst, Sint32 size, SJ sj)
{
	ADX_STM *stm = 0;
	Sint32 i;
	for (i = 0; i < adxstmf_rtim_num; i++) {
		stm = &adxstmf_obj[adxstmf_rtim_ofst + i];
		if (stm->used == 0)
			break;
	}
	if (i == adxstmf_rtim_num)
		return 0;
	ADXSTMF_SetupHandleMember(stm, fh, ofst, size, sj);
	return stm;
}

// Not in the image: unused, dropped by /OPT:REF.
ADX_STM *ADXSTMF_CreateCvfs(void *fh, Sint32 ofst, Sint32 size, SJ sj)
{
	ADX_STM *stm = 0;
	Sint32 i;
	for (i = 0; i < adxstmf_nrml_num; i++) {
		stm = &adxstmf_obj[adxstmf_nrml_ofst + i];
		if (stm->used == 0)
			break;
	}
	if (i == adxstmf_nrml_num)
		return 0;
	ADXSTMF_SetupHandleMember(stm, fh, ofst, size, sj);
	return stm;
}

void ADXSTMF_Destroy(ADX_STM *stm)
{
	memset(stm, 0, sizeof(ADX_STM));
}

// Address: 0x0013BF30
// Status: matching
Sint32 ADXSTM_GetStat(ADX_STM *stm)
{
	return stm->stat;
}

// Address: 0x0013BF40
// Status: matching
Sint32 ADXSTM_Seek(ADX_STM *stm, Sint32 off)
{
	cvFsSeek(stm->fh, stm->base + off, 0);
	return cvFsTell(stm->fh) - stm->base;
}

// Address: 0x0013BF70
// Status: matching
Sint32 ADXSTM_Tell(ADX_STM *stm)
{
	if (stm->fh != 0)
		return cvFsTell(stm->fh) - stm->base;
	return 0;
}

// Address: 0x0013BF90
// Status: matching
// The count of bytes read is cleared in each arm; the compiler makes one store of the two.
Sint32 ADXSTM_Start(ADX_STM *stm)
{
	if (stm->size == 0) {
		stm->readBytes = 0;
		stm->startPos = 0;
		stm->stat = 3;
		return 1;
	}
	stm->readBytes = 0;
	stm->stat = 2;
	stm->startPos = ADXSTM_Tell(stm);
	stm->rtryCnt = 0;
	return 1;
}

// Address: 0x0013BFF0
// Status: matching
void ADXSTM_Stop(ADX_STM *stm)
{
	stm->stat = 1;
	if (stm->busy == 1 && stm->fh != 0) {
		cvFsStopTr(stm->fh);
		stm->busy = 0;
	}
}

// Address: 0x0013C020
// Status: matching
void ADXSTM_EntryEosFunc(ADX_STM *stm, void (*func)(void *obj), void *obj)
{
	stm->eosFunc = func;
	stm->eosObj = obj;
}

// Address: 0x0013C040
// Status: matching
void ADXSTM_SetEos(ADX_STM *stm, Sint32 n)
{
	if (n < 0)
		n = (stm->size + 0x7ff) / 2048;
	stm->eosSct = n;
}

extern Sint32 cvFsGetStat(void *fh);
extern Sint32 cvFsReqRd(void *fh, Sint32 nsect, Sint8 *buf);
extern Sint32 adxstmf_num_rtry;
extern Sint32 adxstm_sj_internal_error_cnt;
extern void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);

void adxstm_sj_internal_error(void)
{
	adxstm_sj_internal_error_cnt++;
}

// Address: 0x0013C070
// Status: matching
// Server step of one stream: completes the pending sector read (hands the data to the
// joint and counts it), retries after a read error up to adxstmf_num_rtry times, and
// starts the next read of up to maxReqSct sectors when the joint has room.
void adxstmf_stat_exec(ADX_STM *stm)
{
	SJ sj = stm->sj;
	SJCK ck1;
	SJCK ck2;
	Sint32 stat;
	Sint32 nbyte;
	Sint32 n;
	Sint32 eos;
	Sint32 pos;
	if (stm->busy == 1) {
		stat = cvFsGetStat(stm->fh);
		if (stat == 1) {
			nbyte = stm->reqSct * 2048;
			SJ_SplitChunk(&stm->chunk, nbyte, &ck1, &ck2);
			sj->vtbl->PutChunk(sj, 1, &ck1);
			sj->vtbl->UngetChunk(sj, 0, &ck2);
			if (ADXSTM_Tell(stm) == stm->eosSct && stm->eosFunc != 0)
				stm->eosFunc(stm->eosObj);
			stm->readBytes += nbyte;
			stm->busy = 0;
			if (ADXSTM_Tell(stm) >= (stm->size + 0x7ff) / 2048)
				stm->stat = 3;
			stm->rtryCnt = 0;
		} else if (stat == 3) {
			sj->vtbl->UngetChunk(sj, 0, &stm->chunk);
			if (adxstmf_num_rtry >= 0) {
				if (stm->rtryCnt >= adxstmf_num_rtry)
					stm->stat = 4;
				else
					stm->rtryCnt++;
			}
			stm->busy = 0;
		}
	}
	if (stm->busy == 0) {
		if (sj != 0 && sj->vtbl != 0) {
			if (sj->vtbl->GetNumData(sj, 1) < stm->bufMin) {
				sj->vtbl->GetChunk(sj, 0, stm->bufMax, &stm->chunk);
				n = stm->chunk.len / 2048;
				eos = stm->eosSct;
				pos = ADXSTM_Tell(stm);
				n = (n < eos - pos) ? n : eos - pos;
				n = (n < stm->maxReqSct) ? n : stm->maxReqSct;
				if (n == 0) {
					sj->vtbl->UngetChunk(sj, 0, &stm->chunk);
					return;
				}
				stm->reqSct = cvFsReqRd(stm->fh, n, stm->chunk.data);
				if (stm->reqSct <= 0) {
					sj->vtbl->UngetChunk(sj, 0, &stm->chunk);
					if (cvFsGetStat(stm->fh) == 3 && adxstmf_num_rtry >= 0) {
						if (stm->rtryCnt >= adxstmf_num_rtry)
							stm->stat = 4;
						else
							stm->rtryCnt++;
					}
				} else {
					stm->busy = 1;
				}
			}
		} else {
			adxstm_sj_internal_error();
		}
	}
}

void ADXSTMF_ExecHndl(ADX_STM *stm)
{
	if (stm->stat == 2)
		adxstmf_stat_exec(stm);
}

// Address: 0x0013C290
// Status: matching
void ADXSTM_ExecServer(void)
{
	Sint32 i;
	for (i = 0; i < 40; i++) {
		if (adxstmf_obj[i].used == 1)
			ADXSTMF_ExecHndl(&adxstmf_obj[i]);
	}
}

// Address: 0x0013C2C0
// Status: matching
Sint32 ADXSTM_GetCurOfst(ADX_STM *stm, Sint32 *ofst)
{
	*ofst = ADXSTM_Tell(stm) - stm->startPos;
	return 1;
}

// Address: 0x0013C300
// Status: matching
Sint32 ADXSTM_SetBufSize(ADX_STM *stm, Sint32 a, Sint32 b)
{
	stm->bufMin = a;
	stm->bufMax = b;
	return 1;
}

// Not in the image: unused, dropped by /OPT:REF.
ADX_STM *ADXSTM_OpenFileRangeEx(const char *fname, void *dir, Sint32 ofst, Sint32 nsct, SJ sj)
{
	void *fh = cvFsOpen(fname, dir, 0);
	ADX_STM *stm;
	if (fh == 0) {
		ADXERR_CallErrFunc2("E0041206 ADXSTM_OpenFnameRang: can't open ", fname);
		return 0;
	}
	stm = ADXSTMF_CreateCvfs(fh, ofst, nsct * 2048, sj);
	if (stm != 0)
		ADXSTM_Seek(stm, 0);
	return stm;
}

// Address: 0x0013C320
// Status: matching
ADX_STM *ADXSTM_OpenFileRangeExRt(const char *fname, void *dir, Sint32 ofst, Sint32 nsct, SJ sj)
{
	void *fh = cvFsOpen(fname, dir, 0);
	ADX_STM *stm;
	if (fh == 0) {
		ADXERR_CallErrFunc2("E00041205 ADXSTM_OpenFnameRangeExRt: can't open ", fname);
		return 0;
	}
	stm = ADXSTMF_CreateCvfsRt(fh, ofst, nsct * 2048, sj);
	if (stm != 0)
		ADXSTM_Seek(stm, 0);
	return stm;
}

// Address: 0x0013C390
// Status: matching
ADX_STM *ADXSTM_OpenFnameEx(const char *fname, SJ sj)
{
	Sint32 size = cvFsGetFileSize(fname);
	void *fh = cvFsOpen(fname, 0, 0);
	ADX_STM *stm;
	if (fh == 0) {
		ADXERR_CallErrFunc2("E00041205 ADXSTM_OpenFnameEx: can't open ", fname);
		return 0;
	}
	stm = ADXSTMF_CreateCvfsRt(fh, 0, size, sj);
	if (stm != 0)
		ADXSTM_Seek(stm, 0);
	return stm;
}

// Not in the image: unused, dropped by /OPT:REF.
ADX_STM *ADXSTM_OpenFname(const char *fname, SJ sj)
{
	Sint32 size = cvFsGetFileSize(fname);
	void *fh = cvFsOpen(fname, 0, 0);
	ADX_STM *stm;
	if (fh == 0) {
		ADXERR_CallErrFunc2("E00041205 ADXSTM_OpenFnameEx: can't open ", fname);
		return 0;
	}
	stm = ADXSTMF_CreateCvfsRt(fh, 0, size, sj);
	if (stm != 0)
		ADXSTM_Seek(stm, 0);
	return stm;
}

// Address: 0x0013C400
// Status: matching
void ADXSTM_Close(ADX_STM *stm)
{
	if (stm != 0) {
		ADXSTM_Stop(stm);
		if (stm->fh != 0)
			cvFsClose(stm->fh);
		ADXSTMF_Destroy(stm);
	}
}

// Address: 0x0022DB28
Sint32 adxstmf_rtim_num = 8;

// Address: 0x0022DB2C
Sint32 adxstmf_nrml_ofst = 8;

// Address: 0x0022DB30
Sint32 adxstmf_nrml_num = 0x20;

// Address: 0x0025EFE0
Sint32 adxstmf_rtim_ofst = 0;

// Address: 0x0025EFE4
Sint32 adxstmf_num_rtry = 0;

// Address: 0x0025EFE8
Sint32 adxstm_sj_internal_error_cnt = 0;
