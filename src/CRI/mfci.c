// CompileFlags: /O2 /Gy
/* CRI mfCi: mfci.obj of the CRI ADX library. It reads "files" that lie in memory: the name is
   "AAAAAAAA.SSSSSSSS", the hexadecimal address and size. A handle is a 0x38 byte slot of a table of 40. */
#include "cri_cvfs.h"

typedef struct {
	Uint8 used;
	Sint8 stat;
	Sint8 pad_0x02[2];
	Sint32 secsize;
	Sint32 size;
	Sint32 nsect;
	Sint32 pos;
	Sint32 lastbytes;
	Sint32 nreq;
	char name[20];
	Sint32 off;
	Sint32 len;
} MFCI_OBJ;
typedef MFCI_OBJ *MFCI;

extern void (*mfci_err_func)();
extern void *mfci_err_obj;
extern CVFS_DEV_IF mfci_vtbl;

extern void SVM_Lock(void);
extern void SVM_Unlock(void);
extern unsigned long strtoul(const char *s, char **endp, int base);

extern int __cdecl sprintf(char *, const char *, ...);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
#pragma intrinsic(strlen, strcpy)
extern void *memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memcpy)
extern void *memset(void *, int, unsigned int);

// Address: 0x00272C20
char mfci_err_str[300];

// Address: 0x00272D60
MFCI_OBJ mfci_obj[40];
#pragma intrinsic(memset)

static const char *const volatile mfci_build = "\nMFCI/XB Ver.1.02 Build:Dec 10 2001 17:51:35\n";

void mfCrsLock(void)
{
	SVM_Lock();
}

void mfCrsUnlock(void)
{
	SVM_Unlock();
}

// Address: 0x00140CC0
// Status: matching
CVFS_DEV_IF *mfCiGetInterface(void)
{
	(void)mfci_build;
	return &mfci_vtbl;
}

void mfci_call_errfn(MFCI h, const char *msg)
{
	if (mfci_err_func != 0)
		mfci_err_func(mfci_err_obj, msg, h);
}

// Address: 0x00140CD0
// Status: matching
Uint32 mfci_get_adr_size(const char *name, Uint32 *size)
{
	char *endp;
	Uint32 addr;
	if (strlen(name) != 17) {
		sprintf(mfci_err_str, "E01100308:length of '%s' is not 17 bytes.(mfci_get_adr_size)", name);
		mfci_call_errfn(0, mfci_err_str);
	}
	if (name[8] != '.') {
		sprintf(mfci_err_str, "E01100309:illegal file name format '%s'(mfci_get_adr_size)", name);
		mfci_call_errfn(0, mfci_err_str);
	}
	endp = (char *)name;
	addr = strtoul(name, &endp, 16);
	if (*endp != 0)
		endp++;
	if (size != 0)
		*size = strtoul(endp, &endp, 16);
	return addr;
}

// The linker keeps one copy of the empty functions.
void mfCiExecServer(void)
{
}

// Address: 0x00140DA0
// Status: matching
void mfCiEntryErrFunc(void (*func)(), void *obj)
{
	mfci_err_func = func;
	mfci_err_obj = obj;
}

// Address: 0x00140DC0
// Status: matching
Sint32 mfCiGetFileSize(const char *name)
{
	Uint32 size;
	mfci_get_adr_size(name, &size);
	return size;
}

// Address: 0x00140DE0
// Status: matching
MFCI mfci_alloc(void)
{
	MFCI found = 0;
	Sint32 i;
	for (i = 0; i < 40; i++) {
		if (mfci_obj[i].used == 0) {
			found = &mfci_obj[i];
			break;
		}
	}
	return found;
}

void mfci_free(MFCI h)
{
	h->used = 0;
}

// Address: 0x00140E10
// Status: matching
void mfci_reset_hn(MFCI h)
{
	h->secsize = 0x800;
	h->size = mfCiGetFileSize(h->name);
	h->used = 1;
	h->nsect = (h->size + h->secsize - 1) / h->secsize;
	h->pos = 0;
	h->nreq = 0;
	h->lastbytes = 0;
	h->stat = 0;
}

// Address: 0x00140E60
// Status: matching
void *mfCiOpen(const char *fname, void *dir, Sint32 rw)
{
	MFCI h;
	if (fname == 0) {
		mfci_call_errfn(0, "E01100301:fname is null.(mfCiOpen)");
		return 0;
	}
	if (rw != 0) {
		mfci_call_errfn(0, "E01100302:rw is illigal.(mfCiOpen)");
		return 0;
	}
	h = mfci_alloc();
	if (h == 0) {
		mfci_call_errfn(0, "E01100303:not enough handle resource.(mfCiOpen)");
		return 0;
	}
	strcpy(h->name, fname);
	mfci_reset_hn(h);
	return h;
}

// Address: 0x00140F00
// Status: matching
// Both clamps read and write the member, not a local: that read keeps the first store alive and
// keeps the value in eax, which a local `pos` loses to dead-store removal.
Sint32 mfCiSeek(void *hn, Sint32 off, Sint32 mode)
{
	MFCI h = (MFCI)hn;
	if (h == 0) {
		mfci_call_errfn(h, "E01100305:handl is null.");
		return 0;
	}
	mfCrsLock();
	if (mode == 0)
		h->pos = off;
	else if (mode == 2)
		h->pos = h->nsect + off;
	else if (mode == 1)
		h->pos += off;
	h->pos = (h->pos >= h->nsect) ? h->nsect : h->pos;
	h->pos = (h->pos <= 0) ? 0 : h->pos;
	mfCrsUnlock();
	return h->pos;
}

// Address: 0x00140F90
// Status: matching
Sint32 mfCiTell(void *hn)
{
	MFCI h = (MFCI)hn;
	if (h == 0) {
		mfci_call_errfn(h, "E01100306:handl is null.");
		return 0;
	}
	return h->pos;
}

// Address: 0x00140FC0
// Status: matching
// The count is a MIN style ternary and the byte offset is computed before the length, which VC7 reverses.
Sint32 mfCiReqRd(void *hn, Sint32 nsct, void *buf)
{
	MFCI h = (MFCI)hn;
	Sint32 n;
	Sint32 pos;
	Sint32 off;
	Sint32 bytes;
	Sint32 total;
	Sint32 avail;
	Sint32 base;
	if (h == 0) {
		mfci_call_errfn(h, "E01100307:handl is null.");
		return 0;
	}
	if (nsct < 0) {
		mfci_call_errfn(h, "E01100308:nsct < 0.(mfCiReqRd)");
		return 0;
	}
	if (buf == 0) {
		mfci_call_errfn(h, "E01100309:buf is null.(mfCiReqRd)");
		return 0;
	}
	if (nsct == 0) {
		h->stat = 1;
		return 0;
	}
	mfCrsLock();
	pos = h->pos;
	h->lastbytes = 0;
	n = (nsct < h->nsect - pos) ? nsct : h->nsect - pos;
	off = h->secsize * pos;
	bytes = h->secsize * n;
	h->nreq = n;
	if (bytes == 0) {
		h->stat = 1;
		mfCrsUnlock();
		return 0;
	}
	h->off = off;
	h->len = bytes;
	h->stat = 2;
	base = mfci_get_adr_size(h->name, (Uint32 *)&total);
	avail = total - h->off;
	if (h->len <= avail)
		avail = h->len;
	memcpy(buf, (void *)(h->off + base), h->len);
	memset((char *)buf + avail, 0, h->len - avail);
	h->lastbytes = h->secsize * h->nreq;
	h->pos += h->nreq;
	h->stat = 1;
	mfCrsUnlock();
	return h->nreq;
}

// Address: 0x00141110
// Status: matching
void mfCiStopTr(void *hn)
{
	MFCI h = (MFCI)hn;
	if (h == 0) {
		mfci_call_errfn(h, "E0092912:handl is null.");
		return;
	}
	mfCrsLock();
	h->stat = 0;
	mfCrsUnlock();
}

// Address: 0x00141150
// Status: matching
Sint32 mfCiGetStat(void *hn)
{
	MFCI h = (MFCI)hn;
	if (h == 0) {
		mfci_call_errfn(h, "E0092912:handl is null.");
		return 0;
	}
	return h->stat;
}

// Address: 0x00141180
// Status: matching
Sint32 mfCiGetSctLen(void *hn)
{
	MFCI h = (MFCI)hn;
	if (h == 0) {
		mfci_call_errfn(h, "E0040301:handl is null.");
		return 0;
	}
	return h->secsize;
}

// Address: 0x001411B0
// Status: matching
void mfCiSetSctLen(void *hn, Sint32 size)
{
	MFCI h = (MFCI)hn;
	Sint32 bytes;
	if (h == 0) {
		mfci_call_errfn(h, "E0040302:handl is null.");
		return;
	}
	bytes = h->secsize * h->pos;
	h->secsize = size;
	h->nsect = (h->size + size - 1) / size;
	h->pos = bytes / size;
	h->lastbytes = h->nreq * size;
}

// Address: 0x00141210
// Status: matching
Sint32 mfCiGetNumTr(void *hn)
{
	MFCI h = (MFCI)hn;
	if (h == 0) {
		mfci_call_errfn(h, "E0092912:handl is null.");
		return 0;
	}
	return h->lastbytes;
}

// Not in the image: unused, dropped by /OPT:REF.
void *mfCiOpenEntry(Sint32 entry, void *dir, Sint32 rw)
{
	MFCI h;
	if (entry <= 0) {
		mfci_call_errfn(0, "E1041001:invalid entry number.(mfCiOpenEntry)");
		return 0;
	}
	if (rw != 0) {
		mfci_call_errfn(0, "E1041002:rw is illigal.(mfCiOpenEntry)");
		return 0;
	}
	h = mfci_alloc();
	if (h == 0) {
		mfci_call_errfn(0, "E1041002:not enough handle resource.(mfCiOpenEntry)");
		return 0;
	}
	mfci_reset_hn(h);
	return h;
}

// Address: 0x00141240
// Status: matching
void mfCiClose(void *hn)
{
	MFCI h = (MFCI)hn;
	if (h == 0)
		return;
	mfCiStopTr(h);
	if (h->used == 1) {
		mfci_free(h);
		memset(h, 0, sizeof(MFCI_OBJ));
	}
}

// Address: 0x0022DC00
CVFS_DEV_IF mfci_vtbl = {
	mfCiExecServer,
	mfCiEntryErrFunc,
	mfCiGetFileSize,
	0,
	mfCiOpen,
	mfCiClose,
	mfCiSeek,
	mfCiTell,
	mfCiReqRd,
	0,
	mfCiStopTr,
	mfCiGetStat,
	mfCiGetSctLen,
	mfCiSetSctLen,
	mfCiGetNumTr,
};

// Address: 0x002615DC
void (*mfci_err_func)() = {0};

// Address: 0x002615E0
void * mfci_err_obj = 0;
