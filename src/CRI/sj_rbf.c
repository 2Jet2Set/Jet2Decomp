// CompileFlags: /O2 /Gy
/* CRI's stream joint over a ring buffer (SJRBF): sj_rbf.obj of the CRI SJ library. A ring of bufsize bytes and
   behind it xsize bytes that mirror its start; id 0 is the free area, id 1 the data. There is a pool of 256. */
#include "cri.h"

typedef struct {
	SJ_IF *vtbl;
	Sint32 used;
	UUID *uuid;
	Sint32 ndata;
	Sint32 nfree;
	Sint32 freepos;
	Sint32 datapos;
	Sint8 *buf;
	Sint32 bufsize;
	Sint32 xsize;
	void (*errfn)(void *obj, Sint32 ecode);
	void *errobj;
} SJRBF;

extern Sint32 sjrbf_init_cnt;
extern SJ_IF sjrbf_vtbl;
extern const UUID sjrbf_uuid;

extern void *memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memcpy)
extern void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)

extern void SJCRS_Lock(void);
extern void SJCRS_Unlock(void);

// Address: 0x00277180
SJRBF sjrbf_obj[256];

// Address: 0x0013F900
// Status: matching
void SJRBF_Error(void *obj, Sint32 ecode)
{
	while (1)
		;
}

// Address: 0x0013F910
// Status: matching
void SJRBF_Init(void)
{
	if (sjrbf_init_cnt == 0)
		memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
	sjrbf_init_cnt++;
}

// Address: 0x0013F930
// Status: matching
void SJRBF_Finish(void)
{
	sjrbf_init_cnt--;
	if (sjrbf_init_cnt == 0)
		memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
}

UUID *SJRBF_GetUuid(SJ sj)
{
	SJRBF *rbf = (SJRBF *)sj;
	return rbf->uuid;
}

void SJRBF_EntryErrFunc(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj)
{
	SJRBF *rbf = (SJRBF *)sj;
	rbf->errfn = func;
	rbf->errobj = obj;
}

// Address: 0x0013F950
// Status: matching
void SJRBF_Destroy(SJ sj)
{
	SJRBF *rbf = (SJRBF *)sj;
	SJCRS_Lock();
	if (rbf != 0) {
		memset(rbf, 0, sizeof(SJRBF));
		rbf->used = 0;
	}
	SJCRS_Unlock();
}

// Address: 0x0013F980
// Status: matching
void SJRBF_Reset(SJ sj)
{
	SJRBF *rbf = (SJRBF *)sj;
	rbf->ndata = 0;
	rbf->nfree = rbf->bufsize;
	rbf->freepos = 0;
	rbf->datapos = 0;
}

// Address: 0x0013F9A0
// Status: matching
Sint32 SJRBF_GetNumData(SJ sj, Sint32 id)
{
	SJRBF *rbf = (SJRBF *)sj;
	if (id == SJ_LIN_DATA)
		return rbf->ndata;
	if (id == SJ_LIN_FREE)
		return rbf->nfree;
	if (rbf->errfn != 0)
		rbf->errfn(rbf->errobj, SJ_ERR_PRM);
	return 0;
}

// Address: 0x0013F9E0
// Status: matching
// Both clamps are MIN style ternaries assigned straight to ck->len: the macro evaluates the sum where the
// comparison needs it, which sets the load order an if statement on a local does not.
void SJRBF_GetChunk(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck)
{
	SJRBF *rbf = (SJRBF *)sj;
	SJCRS_Lock();
	if (id == SJ_LIN_FREE) {
		ck->len = (rbf->nfree < (rbf->xsize - rbf->freepos + rbf->bufsize)) ? rbf->nfree : (rbf->xsize - rbf->freepos + rbf->bufsize);
		ck->len = (ck->len < nbyte) ? ck->len : nbyte;
		ck->data = rbf->buf + rbf->freepos;
		rbf->freepos = (rbf->freepos + ck->len) % rbf->bufsize;
		rbf->nfree -= ck->len;
	} else if (id == SJ_LIN_DATA) {
		ck->len = (rbf->ndata < (rbf->xsize - rbf->datapos + rbf->bufsize)) ? rbf->ndata : (rbf->xsize - rbf->datapos + rbf->bufsize);
		ck->len = (ck->len < nbyte) ? ck->len : nbyte;
		ck->data = rbf->buf + rbf->datapos;
		rbf->datapos = (rbf->datapos + ck->len) % rbf->bufsize;
		rbf->ndata -= ck->len;
	} else {
		ck->len = 0;
		ck->data = 0;
		if (rbf->errfn != 0)
			rbf->errfn(rbf->errobj, SJ_ERR_PRM);
	}
	SJCRS_Unlock();
}

// Address: 0x0013FAD0
// Status: matching
// The wrap-around end is recomputed from ck (not from pos), and the two clamps are written
// in opposite senses: both are what the register choice in the copies requires.
void SJRBF_PutChunk(SJ sj, Sint32 id, SJCK *ck)
{
	SJRBF *rbf = (SJRBF *)sj;
	Sint32 pos;
	Sint32 end;
	Sint32 n;
	if (ck->len <= 0 || ck->data == 0)
		return;
	SJCRS_Lock();
	if (id == SJ_LIN_DATA) {
		rbf->ndata += ck->len;
		pos = ck->data - rbf->buf;
		if (pos < rbf->xsize) {
			n = rbf->xsize - pos;
			if (ck->len < n)
				n = ck->len;
			memcpy(rbf->buf + rbf->bufsize + pos, ck->data, n);
		}
		end = ck->len + (ck->data - rbf->buf);
		if (end > rbf->bufsize) {
			n = ck->len;
			if (n >= end - rbf->bufsize)
				n = end - rbf->bufsize;
			memcpy(rbf->buf, rbf->buf + end - n, n);
		}
	} else if (id == SJ_LIN_FREE) {
		rbf->nfree += ck->len;
	} else {
		ck->len = 0;
		ck->data = 0;
		if (rbf->errfn != 0)
			rbf->errfn(rbf->errobj, SJ_ERR_PRM);
	}
	SJCRS_Unlock();
}

// Address: 0x0013FBC0
// Status: matching
void SJRBF_UngetChunk(SJ sj, Sint32 id, SJCK *ck)
{
	SJRBF *rbf = (SJRBF *)sj;
	Sint32 pos;
	if (ck->len <= 0 || ck->data == 0)
		return;
	SJCRS_Lock();
	if (id == SJ_LIN_FREE) {
		pos = (rbf->bufsize - ck->len + rbf->freepos) % rbf->bufsize;
		if (pos == (ck->data - rbf->buf) % rbf->bufsize) {
			rbf->freepos = pos;
			rbf->nfree += ck->len;
		} else if (rbf->errfn != 0) {
			rbf->errfn(rbf->errobj, SJ_ERR_PRM);
		}
	} else if (id == SJ_LIN_DATA) {
		pos = (rbf->bufsize - ck->len + rbf->datapos) % rbf->bufsize;
		if (pos == (ck->data - rbf->buf) % rbf->bufsize) {
			rbf->datapos = pos;
			rbf->ndata += ck->len;
		} else if (rbf->errfn != 0) {
			rbf->errfn(rbf->errobj, SJ_ERR_PRM);
		}
	} else {
		ck->len = 0;
		ck->data = 0;
		if (rbf->errfn != 0)
			rbf->errfn(rbf->errobj, SJ_ERR_PRM);
	}
	SJCRS_Unlock();
}

// Address: 0x0013FCA0
// Status: matching
Sint32 SJRBF_IsGetChunk(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte)
{
	SJRBF *rbf = (SJRBF *)sj;
	Sint32 len;
	SJCRS_Lock();
	if (id == SJ_LIN_FREE) {
		len = (rbf->nfree < (rbf->xsize - rbf->freepos + rbf->bufsize)) ? rbf->nfree : (rbf->xsize - rbf->freepos + rbf->bufsize);
		len = (len < nbyte) ? len : nbyte;
	} else if (id == SJ_LIN_DATA) {
		len = (rbf->ndata < (rbf->xsize - rbf->datapos + rbf->bufsize)) ? rbf->ndata : (rbf->xsize - rbf->datapos + rbf->bufsize);
		len = (len < nbyte) ? len : nbyte;
	} else {
		len = 0;
		if (rbf->errfn != 0)
			rbf->errfn(rbf->errobj, SJ_ERR_PRM);
	}
	*rbyte = len;
	SJCRS_Unlock();
	return len == nbyte;
}

// Address: 0x0013FD30
// Status: matching
Sint8 *SJRBF_GetBufPtr(SJ sj)
{
	SJRBF *rbf = (SJRBF *)sj;
	return rbf->buf;
}

// Address: 0x0013FD40
// Status: matching
Sint32 SJRBF_GetBufSize(SJ sj)
{
	SJRBF *rbf = (SJRBF *)sj;
	return rbf->bufsize;
}

// Address: 0x0013FD50
// Status: matching
Sint32 SJRBF_GetXtrSize(SJ sj)
{
	SJRBF *rbf = (SJRBF *)sj;
	return rbf->xsize;
}

// Address: 0x0013FD60
// Status: matching
// One shared unlock and return of rbf: with an early return of 0 the null result is folded
// into eax instead of living in esi.
SJ SJRBF_Create(Sint8 *buf, Sint32 bsize, Sint32 xsize)
{
	SJRBF *rbf;
	Sint32 i;
	SJCRS_Lock();
	for (i = 0; i < 256; i++) {
		if (sjrbf_obj[i].used == 0)
			break;
	}
	if (i == 256) {
		rbf = 0;
	} else {
		rbf = &sjrbf_obj[i];
		rbf->buf = buf;
		rbf->used = 1;
		rbf->vtbl = &sjrbf_vtbl;
		rbf->bufsize = bsize;
		rbf->xsize = xsize;
		rbf->uuid = (UUID *)&sjrbf_uuid;
		rbf->errfn = SJRBF_Error;
		rbf->errobj = rbf;
		SJRBF_Reset((SJ)rbf);
	}
	SJCRS_Unlock();
	return (SJ)rbf;
}

// Address: 0x0022DB34
char *sj_build = "\nSJ Ver.6.02 Build:Dec 10 2001 17:51:36\n";

// Address: 0x0022DB38
SJ_IF sjrbf_vtbl = {
	0, 0, 0,
	SJRBF_Destroy, SJRBF_GetUuid, SJRBF_Reset, SJRBF_GetChunk, SJRBF_UngetChunk,
	SJRBF_PutChunk, SJRBF_GetNumData, SJRBF_IsGetChunk, SJRBF_EntryErrFunc
};

// Address: 0x001DF748
const UUID sjrbf_uuid = { 0x3b9a9e81, 0x0dbb, 0x11d2, { 0xa6, 0xbf, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

// Address: 0x002615B8
Sint32 sjrbf_init_cnt = 0;
