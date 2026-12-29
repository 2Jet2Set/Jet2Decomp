// CompileFlags: /O2 /Gy
/* CRI's stream joint over a fixed memory block (SJMEM): sj_mem.obj of the CRI SJ library. Only id 1 (data) is
   served; there is a pool of 32. */
#include "cri.h"

typedef struct {
	SJ_IF *vtbl;
	Sint32 used;
	UUID *uuid;
	Sint32 ndata;
	Sint32 readpos;
	Sint8 *buf;
	Sint32 size;
	void (*errfn)(void *obj, Sint32 ecode);
	void *errobj;
} SJMEM;

extern Sint32 sjmem_init_cnt;
extern SJ_IF sjmem_vtbl;
extern const UUID sjmem_uuid;

extern void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)

extern void SJCRS_Lock(void);
extern void SJCRS_Unlock(void);

// Address: 0x00276D00
SJMEM sjmem_obj[32];

// Not in the image: unused, dropped by /OPT:REF (in CRI's sj_mem.obj).
void SJMEM_Error(void *obj, Sint32 ecode)
{
	while (1)
		;
}

// Address: 0x0013FE40
// Status: matching
void SJMEM_Init(void)
{
	if (sjmem_init_cnt == 0)
		memset(sjmem_obj, 0, sizeof(sjmem_obj));
	sjmem_init_cnt++;
}

// Address: 0x0013FE60
// Status: matching
void SJMEM_Finish(void)
{
	sjmem_init_cnt--;
	if (sjmem_init_cnt == 0)
		memset(sjmem_obj, 0, sizeof(sjmem_obj));
}

// Address: 0x0013FE80
// Status: matching
void SJMEM_Destroy(SJ sj)
{
	SJMEM *mem = (SJMEM *)sj;
	if (mem != 0) {
		memset(mem, 0, sizeof(SJMEM));
		mem->used = 0;
	}
}

UUID *SJMEM_GetUuid(SJ sj)
{
	SJMEM *mem = (SJMEM *)sj;
	return mem->uuid;
}

// Address: 0x0013FEA0
// Status: matching
void SJMEM_EntryErrFunc(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj)
{
	SJMEM *mem = (SJMEM *)sj;
	mem->errfn = func;
	mem->errobj = obj;
}

// Address: 0x0013FEC0
// Status: matching
void SJMEM_Reset(SJ sj)
{
	SJMEM *mem = (SJMEM *)sj;
	mem->ndata = mem->size;
	mem->readpos = 0;
}

// Address: 0x0013FEE0
// Status: matching
Sint32 SJMEM_GetNumData(SJ sj, Sint32 id)
{
	SJMEM *mem = (SJMEM *)sj;
	if (id == SJ_LIN_DATA)
		return mem->ndata;
	if (id != SJ_LIN_FREE && mem->errfn != 0)
		mem->errfn(mem->errobj, SJ_ERR_PRM);
	return 0;
}

// Address: 0x0013FF10
// Status: matching
void SJMEM_GetChunk(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck)
{
	SJMEM *mem = (SJMEM *)sj;
	Sint32 n;
	SJCRS_Lock();
	if (id == SJ_LIN_FREE) {
		ck->len = 0;
		ck->data = 0;
		SJCRS_Unlock();
		return;
	}
	if (id == SJ_LIN_DATA) {
		n = mem->ndata;
		if (n >= nbyte)
			n = nbyte;
		ck->len = n;
		ck->data = mem->buf + mem->readpos;
		mem->readpos += n;
		mem->ndata -= ck->len;
		SJCRS_Unlock();
		return;
	}
	ck->len = 0;
	ck->data = 0;
	if (mem->errfn != 0)
		mem->errfn(mem->errobj, SJ_ERR_PRM);
	SJCRS_Unlock();
}

// Address: 0x0013FF90
// Status: matching
void SJMEM_PutChunk(SJ sj, Sint32 id, SJCK *ck)
{
	SJMEM *mem = (SJMEM *)sj;
	if (ck->len <= 0 || ck->data == 0)
		return;
	SJCRS_Lock();
	if (id != SJ_LIN_FREE && id != SJ_LIN_DATA) {
		ck->len = 0;
		ck->data = 0;
		if (mem->errfn != 0)
			mem->errfn(mem->errobj, SJ_ERR_PRM);
	}
	SJCRS_Unlock();
}

// Address: 0x0013FFE0
// Status: matching
// One unlock after the id chain, and the two clamps written as MIN/MAX style ternaries on the members.
void SJMEM_UngetChunk(SJ sj, Sint32 id, SJCK *ck)
{
	SJMEM *mem = (SJMEM *)sj;
	if (ck->len <= 0 || ck->data == 0)
		return;
	SJCRS_Lock();
	if (id == SJ_LIN_FREE) {
		if (mem->errfn != 0)
			mem->errfn(mem->errobj, SJ_ERR_PRM);
	} else if (id == SJ_LIN_DATA) {
		mem->readpos = (mem->readpos - ck->len <= 0) ? 0 : mem->readpos - ck->len;
		mem->ndata = (mem->size < mem->ndata + ck->len) ? mem->size : mem->ndata + ck->len;
		if (mem->readpos != ck->data - mem->buf && mem->errfn != 0)
			mem->errfn(mem->errobj, SJ_ERR_PRM);
	} else {
		ck->len = 0;
		ck->data = 0;
		if (mem->errfn != 0)
			mem->errfn(mem->errobj, SJ_ERR_PRM);
	}
	SJCRS_Unlock();
}

// Address: 0x00140090
// Status: matching
Sint32 SJMEM_IsGetChunk(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte)
{
	SJMEM *mem = (SJMEM *)sj;
	Sint32 n;
	SJCRS_Lock();
	if (id == SJ_LIN_FREE) {
		n = 0;
	} else if (id == SJ_LIN_DATA) {
		n = mem->ndata;
		if (n >= nbyte)
			n = nbyte;
	} else {
		n = 0;
		if (mem->errfn != 0)
			mem->errfn(mem->errobj, SJ_ERR_PRM);
	}
	*rbyte = n;
	SJCRS_Unlock();
	return n == nbyte;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's sj_mem.obj).
Sint8 *SJMEM_GetBufPtr(SJ sj)
{
	SJMEM *mem = (SJMEM *)sj;
	return mem->buf;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's sj_mem.obj).
Sint32 SJMEM_GetBufSize(SJ sj)
{
	SJMEM *mem = (SJMEM *)sj;
	return mem->size;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's sj_mem.obj).
SJ SJMEM_Create(Sint8 *data, Sint32 bsize)
{
	SJMEM *mem;
	Sint32 i;
	for (i = 0; i < 32; i++) {
		if (sjmem_obj[i].used == 0)
			break;
	}
	if (i == 32)
		return 0;
	mem = &sjmem_obj[i];
	mem->used = 1;
	mem->vtbl = &sjmem_vtbl;
	mem->buf = data;
	mem->size = bsize;
	mem->uuid = (UUID *)&sjmem_uuid;
	mem->errfn = SJMEM_Error;
	mem->errobj = mem;
	SJMEM_Reset((SJ)mem);
	return (SJ)mem;
}

// Address: 0x0022DB68
SJ_IF sjmem_vtbl = {
	0, 0, 0,
	SJMEM_Destroy, SJMEM_GetUuid, SJMEM_Reset, SJMEM_GetChunk, SJMEM_UngetChunk,
	SJMEM_PutChunk, SJMEM_GetNumData, SJMEM_IsGetChunk, SJMEM_EntryErrFunc
};

// Address: 0x001DF784
const UUID sjmem_uuid = { 0xdd9eee41, 0x1679, 0x11d2, { 0x93, 0x6c, 0x00, 0x60, 0x08, 0x94, 0x48, 0xbc } };

// Address: 0x002615BC
Sint32 sjmem_init_cnt = 0;
