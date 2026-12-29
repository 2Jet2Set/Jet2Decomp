// CompileFlags: /O2 /Gy
/* CRI's stream joint over a list of chunks (SJUNI): sj_uni.obj of the CRI SJ library. Four lists (ids 0 to 3) of
   memory chunks take their nodes from the object's own pool; in mode 1 adjacent chunks are merged. */
#include "cri_ext.h"

typedef struct _sjuni_ck {
	struct _sjuni_ck *next;
	Sint32 unused_0x04;
	SJCK ck;
} SJUNI_CK;

typedef struct {
	SJ_IF *vtbl;
	Sint8 used;
	Sint8 mode;
	UUID *uuid;
	SJUNI_CK *pool;
	Sint32 npool;
	SJUNI_CK *freelist;
	SJUNI_CK *list[4];
	void (*errfn)(void *obj, Sint32 ecode);
	void *errobj;
} SJUNI;

extern Sint32 sjuni_init_cnt;
extern SJ_IF sjuni_vtbl;
extern const UUID sjuni_uuid;
extern void SJCRS_Lock(void);
extern void SJCRS_Unlock(void);
extern void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);

// Address: 0x0026B020
SJUNI sjuni_obj[64];

// Not in the image: unused, dropped by /OPT:REF (in CRI's sj_uni.obj).
void SJUNI_Error(void *obj, Sint32 ecode)
{
	while (1)
		;
}

// Address: 0x001420D0
// Status: matching
void SJUNI_Init(void)
{
	if (sjuni_init_cnt == 0)
		memset(sjuni_obj, 0, sizeof(sjuni_obj));
	sjuni_init_cnt++;
}

// Address: 0x001420F0
// Status: matching
void SJUNI_Finish(void)
{
	sjuni_init_cnt--;
	if (sjuni_init_cnt == 0)
		memset(sjuni_obj, 0, sizeof(sjuni_obj));
}

// Address: 0x00142110
// Status: matching
void SJUNI_Destroy(SJ sj)
{
	SJUNI *uni = (SJUNI *)sj;
	if (uni != 0) {
		memset(uni, 0, sizeof(SJUNI));
		uni->used = 0;
	}
}

// Address: 0x00142130
// Status: matching
UUID *SJUNI_GetUuid(SJ sj)
{
	SJUNI *uni = (SJUNI *)sj;
	return uni->uuid;
}

// Address: 0x00142140
// Status: matching
void SJUNI_EntryErrFunc(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj)
{
	SJUNI *uni = (SJUNI *)sj;
	uni->errfn = func;
	uni->errobj = obj;
}

// Address: 0x00142160
// Status: matching
void SJUNI_Reset(SJ sj)
{
	SJUNI *uni = (SJUNI *)sj;
	SJUNI_CK *ck = uni->pool;
	Sint32 i;
	uni->freelist = ck;
	for (i = 0; i < uni->npool - 1; i++) {
		ck[i].next = &ck[i + 1];
		ck[i].ck.data = 0;
		ck[i].ck.len = 0;
	}
	ck[i].next = 0;
	ck[i].ck.data = 0;
	ck[i].ck.len = 0;
	for (i = 0; i < 4; i++)
		uni->list[i] = 0;
}

// Address: 0x001421C0
// Status: matching
Sint32 SJUNI_GetNumData(SJ sj, Sint32 id)
{
	SJUNI *uni = (SJUNI *)sj;
	if (id >= 0 && id < 4) {
		Sint32 n = 0;
		SJUNI_CK *ck = uni->list[id];
		while (ck != 0) {
			n += ck->ck.len;
			ck = ck->next;
		}
		return n;
	}
	if (uni->errfn != 0)
		uni->errfn(uni->errobj, SJ_ERR_PRM);
	return 0;
}

// Address: 0x00142210
// Status: matching
// One unlock at the end of the locked region: early returns inside it move the pushes to entry.
void SJUNI_GetChunk(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck)
{
	SJUNI *uni = (SJUNI *)sj;
	SJCK src;
	SJCK rest;
	SJUNI_CK *node;
	if (id < 0 || id >= 4) {
		if (uni->errfn != 0)
			uni->errfn(uni->errobj, SJ_ERR_PRM);
		ck->data = 0;
		ck->len = 0;
		return;
	}
	SJCRS_Lock();
	node = uni->list[id];
	if (node == 0) {
		ck->data = 0;
		ck->len = 0;
	} else {
		src.data = node->ck.data;
		src.len = node->ck.len;
		if (src.len <= nbyte) {
			ck->data = src.data;
			ck->len = src.len;
			uni->list[id] = node->next;
			node->next = uni->freelist;
			uni->freelist = node;
		} else if (uni->mode == 1) {
			SJ_SplitChunk(&src, nbyte, &src, &rest);
			ck->data = src.data;
			ck->len = src.len;
			node->ck.data = rest.data;
			node->ck.len = rest.len;
		} else {
			ck->data = 0;
			ck->len = 0;
		}
	}
	SJCRS_Unlock();
}

// Address: 0x00142320
// Status: matching
void SJUNI_PutChunk(SJ sj, Sint32 id, SJCK *ck)
{
	SJUNI *uni = (SJUNI *)sj;
	SJUNI_CK **link;
	SJUNI_CK *last;
	SJUNI_CK *node;
	if (id < 0 || id >= 4) {
		if (uni->errfn != 0)
			uni->errfn(uni->errobj, SJ_ERR_PRM);
		return;
	}
	if (ck->len <= 0 || ck->data == 0)
		return;
	SJCRS_Lock();
	last = 0;
	for (link = &uni->list[id]; *link != 0; link = &(*link)->next)
		last = *link;
	if (uni->mode == 1 && last != 0 && last->ck.data + last->ck.len == ck->data) {
		last->ck.len += ck->len;
	} else {
		node = uni->freelist;
		if (node == 0) {
			if (uni->errfn != 0)
				uni->errfn(uni->errobj, SJ_ERR_PRM);
		} else {
			uni->freelist = node->next;
			node->next = 0;
			node->ck.data = ck->data;
			node->ck.len = ck->len;
			*link = node;
		}
	}
	SJCRS_Unlock();
}

// Address: 0x00142400
// Status: matching
// The free-list branch and the insert path share one unlock and return.
void SJUNI_UngetChunk(SJ sj, Sint32 id, SJCK *ck)
{
	SJUNI *uni = (SJUNI *)sj;
	if (id >= 0 && id < 4) {
		SJUNI_CK *node;
		if (ck->len <= 0 || ck->data == 0)
			return;
		SJCRS_Lock();
		node = uni->list[id];
		if (uni->mode == 1 && node != 0 && ck->data + ck->len == node->ck.data) {
			node->ck.data = ck->data;
			node->ck.len += ck->len;
			SJCRS_Unlock();
			return;
		}
		node = uni->freelist;
		if (node == 0) {
			if (uni->errfn != 0)
				uni->errfn(uni->errobj, SJ_ERR_PRM);
		} else {
			uni->freelist = node->next;
			node->next = 0;
			node->ck.data = ck->data;
			node->ck.len = ck->len;
			node->next = uni->list[id];
			uni->list[id] = node;
		}
		SJCRS_Unlock();
		return;
	}
	if (uni->errfn != 0)
		uni->errfn(uni->errobj, SJ_ERR_PRM);
}

// Address: 0x001424D0
// Status: matching
Sint32 SJUNI_IsGetChunk(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte)
{
	SJUNI *uni = (SJUNI *)sj;
	SJCK ck;
	*rbyte = 0;
	if (id >= 0 && id < 4) {
		SJUNI_CK *node = uni->list[id];
		if (node != 0) {
			ck = node->ck;
			*rbyte = ck.len;
			if (uni->mode == 1)
				return ck.len >= nbyte;
			return ck.len == nbyte;
		}
	} else if (uni->errfn != 0) {
		uni->errfn(uni->errobj, SJ_ERR_PRM);
	}
	return 0;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's sj_uni.obj).
Sint32 SJUNI_GetNumChunk(SJ sj, Sint32 id)
{
	SJUNI *uni = (SJUNI *)sj;
	SJUNI_CK *ck = uni->list[id];
	Sint32 n = 0;
	while (ck != 0) {
		ck = ck->next;
		n++;
	}
	return n;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's sj_uni.obj).
Sint32 SJUNI_GetNumChainPool(SJ sj)
{
	SJUNI *uni = (SJUNI *)sj;
	SJUNI_CK *ck = uni->freelist;
	Sint32 n = 0;
	while (ck != 0) {
		ck = ck->next;
		n++;
	}
	return n;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's sj_uni.obj).
SJ SJUNI_Create(Sint32 mode, Sint8 *work, Sint32 wksize)
{
	SJUNI *uni;
	Sint32 i;
	for (i = 0; i < 64; i++) {
		if (sjuni_obj[i].used == 0)
			break;
	}
	if (i == 64)
		return 0;
	uni = &sjuni_obj[i];
	uni->mode = mode;
	uni->used = 1;
	uni->vtbl = &sjuni_vtbl;
	uni->uuid = (UUID *)&sjuni_uuid;
	uni->pool = (SJUNI_CK *)work;
	uni->npool = wksize / 16;
	uni->errfn = SJUNI_Error;
	uni->errobj = uni;
	SJUNI_Reset((SJ)uni);
	return (SJ)uni;
}

// Address: 0x0022DCF0
SJ_IF sjuni_vtbl = {
	0, 0, 0,
	SJUNI_Destroy, SJUNI_GetUuid, SJUNI_Reset, SJUNI_GetChunk, SJUNI_UngetChunk,
	SJUNI_PutChunk, SJUNI_GetNumData, SJUNI_IsGetChunk, SJUNI_EntryErrFunc
};

// Address: 0x001DFFB4
const UUID sjuni_uuid = { 0x2e534fa3, 0xaf97, 0x11d2, { 0xa5, 0x27, 0x00, 0x60, 0x08, 0x94, 0x48, 0xbc } };

// Address: 0x00261748
Sint32 sjuni_init_cnt = 0;
