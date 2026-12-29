// CompileFlags: /O2 /Gy
/* CRI's file system front end (cvFs): cri_cvfs.obj of the CRI ADX library. A cvFs handle is {vtbl, obj}; every
   operation checks the handle and the device's function and reports through the registered error function. */
#include "cri_cvfs.h"

typedef struct {
	CVFS_DEV_IF *vtbl;
	void *obj;
} CVFS_HANDLE;

typedef struct {
	CVFS_DEV_IF *dev;
	char name[12];
} CVFS_DEV;

extern void (*cvfs_errfn)();
extern void *cvfs_errobj;
extern CVFS_DEV cvfs_tbl[32];
extern char cvfs_defdev[16];
extern Sint32 cvfs_init_cnt;
extern void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern CVFS_HANDLE cvfs_obj[40];
extern char add_dev_tmp[304];
static const char *const volatile cvfs_build = "\nCVFS/XB Ver.2.23 Build:Dec 10 2001 17:51:34\n";

extern unsigned int strlen(const char *);
extern void *memcpy(void *, const void *, unsigned int);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#pragma intrinsic(strlen, strcpy, memcpy)
// What a device's volume functions are given through OptFn1.
typedef struct {
	void *img;
	const char *name;
	void *prm;
	Sint32 unused_0x0C;
	Sint32 unused_0x10;
} CVFS_VOLUME;

// Address: 0x0013D840
// Status: matching
void cvFsCallUsrErrFn(void *p)
{
	if (cvfs_errfn != 0)
		cvfs_errfn(cvfs_errobj);
}

// Address: 0x0013D860
// Status: matching
void cvFsError(const char *msg)
{
	if (cvfs_errfn != 0)
		cvfs_errfn(cvfs_errobj, msg, 0);
}

// Not in the image: unused, dropped by /OPT:REF.
void cvFsInit(void)
{
	Sint32 i;
	(void)cvfs_build;
	if (cvfs_init_cnt == 0) {
		for (i = 0; i < 40; i++) {
			cvfs_obj[i].vtbl = 0;
			cvfs_obj[i].obj = 0;
		}
		for (i = 0; i < 32; i++)
			cvfs_tbl[i].name[0] = 0;
		memset(cvfs_defdev, 0, 9);
		cvfs_defdev[0] = 0;
	}
	cvfs_init_cnt++;
}

// Address: 0x0013D880
// Status: matching
void cvFsFinish(void)
{
	CVFS_HANDLE *h;
	Sint32 i;
	if (--cvfs_init_cnt == 0) {
		for (i = 0; i < 40; i++) {
			h = &cvfs_obj[i];
			if (h->vtbl != 0)
				h->vtbl->Close(h->obj);
			h->vtbl = 0;
			h->obj = 0;
		}
		for (i = 0; i < 32; i++)
			cvfs_tbl[i].name[0] = 0;
		memset(cvfs_defdev, 0, 9);
		cvfs_defdev[0] = 0;
	}
}

// Address: 0x0013D8F0
// Status: matching
static CVFS_DEV_IF *getDevice(const char *name)
{
	Sint32 len = strlen(name);
	Uint32 i;
	for (i = 0; i < 32; i++) {
		if (strncmp(name, cvfs_tbl[i].name, len) == 0)
			return cvfs_tbl[i].dev;
	}
	return 0;
}

// Address: 0x0013D940
// Status: matching
static void toUpperStr(char *name)
{
	Uint32 len = strlen(name);
	Uint32 i;
	for (i = 0; i < len + 1; i++) {
		if (name[i] >= 'a' && name[i] <= 'z')
			name[i] -= 0x20;
	}
}

// Not in the image: unused, dropped by /OPT:REF.
void cvFsDelDev(const char *name)
{
	Uint32 i;
	Sint32 len;
	if (name == 0) {
		cvFsError("cvFsDelDev #1:illegal device name");
		return;
	}
	len = strlen(name);
	for (i = 0; i < 32; i++) {
		if (strncmp(name, cvfs_tbl[i].name, len) == 0) {
			cvfs_tbl[i].name[0] = 0;
			return;
		}
	}
}

static Sint32 isExistDev(const char *name, Sint32 len)
{
	Sint32 i;
	for (i = 0; i < 32; i++) {
		if (strncmp(name, cvfs_tbl[i].name, len) == 0)
			return 1;
	}
	return 0;
}

// Not in the image: expanded where addDevName calls it.
char *cvFsGetDefDev(void)
{
	return cvfs_defdev;
}

// Address: 0x0013D970
// Status: matching
static CVFS_HANDLE *allocCvFsHn(void)
{
	Sint32 i;
	for (i = 0; i < 40; i++) {
		if (cvfs_obj[i].obj == 0)
			break;
	}
	if (i == 40)
		return 0;
	return &cvfs_obj[i];
}

// Gives a handle back. Expanded at every use, so it has no address; CRI's later library keeps it
// as the static releaseCvFsHn behind the allocator.
static void releaseCvFsHn(CVFS_HANDLE *h)
{
	h->obj = 0;
	h->vtbl = 0;
}

// Address: 0x0013DA40
// Status: matching
// Splits "DEV:file" into the upper-cased device name and the file name.
void getDevName(char *dev, char *file, const char *path)
{
	Sint32 i;
	Sint32 j;
	if (path == 0)
		return;
	for (i = 0; i < 297; i++) {
		if (path[i] == ':' || path[i] == 0)
			break;
		dev[i] = path[i];
	}
	if (path[i] == 0) {
		dev[i] = 0;
		memcpy(file, dev, strlen(dev) + 1);
		dev[0] = 0;
		return;
	}
	dev[i] = 0;
	i++;
	if (i == 2) {
		i = 0;
		dev[0] = 0;
	}
	for (j = i; j < 297; j++) {
		if (path[j] == 0)
			break;
		file[j - i] = path[j];
	}
	file[j - i] = 0;
	toUpperStr(dev);
}

// Address: 0x0013DBE0
// Status: matching
static void getDefDev(char *dst)
{
	Uint32 len = strlen(cvfs_defdev);
	if (cvfs_defdev[0] == 0)
		dst[0] = 0;
	else
		memcpy(dst, cvfs_defdev, len + 1);
}

// Address: 0x0013DC30
// Status: matching
void cvFsClose(CVFS_HANDLE *h)
{
	if (h == 0) {
		cvFsError("cvFsClose #1:handle error");
		return;
	}
	if (h->vtbl->Close != 0) {
		h->vtbl->Close(h->obj);
		releaseCvFsHn(h);
		return;
	}
	cvFsError("cvFsClose #2:vtbl error");
}

// Address: 0x0013DCA0
// Status: matching
Sint32 cvFsTell(CVFS_HANDLE *h)
{
	Sint32 ret;
	if (h == 0) {
		cvFsError("cvFsTell #1:handle error");
		return 0;
	}
	if (h->vtbl->Tell != 0) {
		ret = h->vtbl->Tell(h->obj);
	} else {
		ret = 0;
		cvFsError("cvFsTell #2:vtbl error");
	}
	return ret;
}

// Address: 0x0013DD00
// Status: matching
Sint32 cvFsSeek(CVFS_HANDLE *h, Sint32 off, Sint32 mode)
{
	Sint32 ret;
	if (h == 0) {
		cvFsError("cvFsSeek #1:handle error");
		return 0;
	}
	if (h->vtbl->Seek != 0) {
		ret = h->vtbl->Seek(h->obj, off, mode);
	} else {
		ret = 0;
		cvFsError("cvFsSeek #2:vtbl error");
	}
	return ret;
}

// Address: 0x0013DD70
// Status: matching
Sint32 cvFsReqRd(CVFS_HANDLE *h, Sint32 nsct, void *buf)
{
	Sint32 ret;
	if (h == 0) {
		cvFsError("cvFsReqRd #1:handle error");
		return 0;
	}
	if (h->vtbl->ReqRd != 0) {
		ret = h->vtbl->ReqRd(h->obj, nsct, buf);
	} else {
		ret = 0;
		cvFsError("cvFsReqRd #2:vtbl error");
	}
	return ret;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsReqWr(CVFS_HANDLE *h, Sint32 nsct, void *buf)
{
	Sint32 ret = 0;
	if (h == 0) {
		cvFsError("cvFsReqWr #1:handle error");
		return 0;
	}
	if (h->vtbl->ReqWr != 0)
		ret = h->vtbl->ReqWr(h->obj, nsct, buf);
	else
		cvFsError("cvFsReqWr #2:vtbl error");
	return ret;
}

// Address: 0x0013DDE0
// Status: matching
void cvFsStopTr(CVFS_HANDLE *h)
{
	if (h == 0) {
		cvFsError("cvFsStopTr #1:handle error");
		return;
	}
	if (h->vtbl->StopTr != 0) {
		h->vtbl->StopTr(h->obj);
		return;
	}
	cvFsError("cvFsStopTr #2:vtbl error");
}

// Address: 0x0013DE40
// Status: matching
void cvFsExecServer(void)
{
	Sint32 i;
	for (i = 0; i < 32; i++) {
		if (cvfs_tbl[i].dev != 0 && cvfs_tbl[i].dev->ExecServer != 0)
			cvfs_tbl[i].dev->ExecServer();
	}
}

// Address: 0x0013DE70
// Status: matching
Sint32 cvFsGetStat(CVFS_HANDLE *h)
{
	Sint32 ret = 3;
	if (h == 0) {
		cvFsError("cvFsGetStat #1:handle error");
		return 3;
	}
	if (h->vtbl->GetStat != 0) {
		ret = h->vtbl->GetStat(h->obj);
	} else {
		cvFsError("cvFsGetStat #2:vtbl error");
	}
	return ret;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsGetSctLen(CVFS_HANDLE *h)
{
	Sint32 ret = 0;
	if (h == 0) {
		cvFsError("cvFsGetSctLen #1:handle error");
		return 0;
	}
	if (h->vtbl->GetSctLen != 0)
		ret = h->vtbl->GetSctLen(h->obj);
	else
		cvFsError("cvFsGetSctLen #2:vtbl error");
	return ret;
}

// Not in the image: unused, dropped by /OPT:REF.
void cvFsSetSctLen(CVFS_HANDLE *h, Sint32 len)
{
	if (h == 0) {
		cvFsError("cvFsSetSctLen #3:handle error");
		return;
	}
	if (h->vtbl->SetSctLen != 0) {
		h->vtbl->SetSctLen(h->obj, len);
		return;
	}
	cvFsError("cvFsSetSctLen #4:vtbl error");
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsGetNumTr(CVFS_HANDLE *h)
{
	Sint32 ret = 0;
	if (h == 0) {
		cvFsError("cvFsGetNumTr #1:handle error");
		return 0;
	}
	if (h->vtbl->GetNumTr != 0)
		ret = h->vtbl->GetNumTr(h->obj);
	else
		cvFsError("cvFsGetNumTr #2:vtbl error");
	return ret;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsGetMaxByteRate(CVFS_HANDLE *h)
{
	if (h == 0) {
		cvFsError("cvFsGetMaxByteRate #1:handle error");
		return 0;
	}
	if (h->vtbl->GetMaxByteRate != 0)
		return h->vtbl->GetMaxByteRate(h->obj);
	cvFsError("cvFsGetMaxByteRate #2:vtbl error");
	return 0;
}

// Not in the image: unused, dropped by /OPT:REF.
char *cvFsGetDevName(CVFS_HANDLE *h)
{
	Sint32 i;
	if (h == 0) {
		cvFsError("cvFsGetDevName #1:vtbl error");
		return 0;
	}
	for (i = 0; i < 32; i++) {
		if (cvfs_tbl[i].dev == h->vtbl)
			break;
	}
	return cvfs_tbl[i].name;
}

// Address: 0x0013DEE0
// Status: matching
void cvFsEntryErrFunc(void (*func)(), void *obj)
{
	if (func == 0) {
		cvfs_errfn = 0;
		cvfs_errobj = 0;
		return;
	}
	cvfs_errfn = func;
	cvfs_errobj = obj;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsOptFn1(CVFS_HANDLE *h, Sint32 fn, Sint32 prm1, Sint32 prm2)
{
	Sint32 ret = 0;
	if (h == 0) {
		cvFsError("cvFsOptFn1 #1:handle error");
		return 0;
	}
	if (h->vtbl->OptFn1 != 0)
		ret = h->vtbl->OptFn1(h->obj, fn, prm1, prm2);
	else
		cvFsError("cvFsOptFn1 #2:vtbl error");
	return ret;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsOptFn2(CVFS_HANDLE *h, Sint32 fn, Sint32 prm1, Sint32 prm2)
{
	Sint32 ret = 0;
	if (h == 0) {
		cvFsError("cvFsOptFn2 #1:handle error");
		return 0;
	}
	if (h->vtbl->OptFn2 != 0)
		ret = h->vtbl->OptFn2(h->obj, fn, prm1, prm2);
	else
		cvFsError("cvFsOptFn2 #2:vtbl error");
	return ret;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsSetCurVolume(const char *dev, void *img)
{
	CVFS_DEV_IF *d;
	CVFS_VOLUME vol;
	if (dev == 0) {
		cvFsError("cvFsSetCurVolume #1:illegal device name");
		return -1;
	}
	if (img == 0) {
		cvFsError("cvFsSetCurVolume #2:illegal image handle");
		return -1;
	}
	d = getDevice(dev);
	if (d == 0) {
		cvFsError("cvFsSetCurVolume #3:device not found");
		return -1;
	}
	memset(&vol, 0, sizeof(vol));
	vol.img = img;
	if (d->OptFn1 != 0)
		return d->OptFn1(&vol, 1, 0, 0);
	return -1;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsAddVolumeEx(const char *dev, const char *name, void *img, void *prm)
{
	CVFS_DEV_IF *d;
	CVFS_VOLUME vol;
	if (dev == 0) {
		cvFsError("cvFsAddVolumeEx #1:illegal device name");
		return -1;
	}
	if (name == 0) {
		cvFsError("cvFsAddVolumeEx #2:illegal volume name");
		return -1;
	}
	if (img == 0) {
		cvFsError("cvFsAddVolumeEx #3:illegal image handle");
		return -1;
	}
	d = getDevice(dev);
	if (d == 0) {
		cvFsError("cvFsAddVolumeEx #3:device not found");
		return -1;
	}
	memset(&vol, 0, sizeof(vol));
	vol.img = img;
	vol.name = name;
	vol.prm = prm;
	if (d->OptFn1 != 0)
		return d->OptFn1(&vol, 2, 0, 0);
	return -1;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsDelVolume(const char *dev, const char *name)
{
	CVFS_DEV_IF *d;
	CVFS_VOLUME vol;
	if (dev == 0) {
		cvFsError("cvFsDelVolume #1:illegal device name");
		return -1;
	}
	if (name == 0) {
		cvFsError("cvFsDelVolume #2:illegal volume name");
		return -1;
	}
	d = getDevice(dev);
	if (d == 0) {
		cvFsError("cvFsDelVolume #3:device not found");
		return -1;
	}
	memset(&vol, 0, sizeof(vol));
	vol.name = name;
	if (d->OptFn1 != 0)
		return d->OptFn1(&vol, 3, 0, 0);
	return -1;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsGetVolumeInfo(const char *dev, const char *name, void *prm)
{
	CVFS_DEV_IF *d;
	CVFS_VOLUME vol;
	if (dev == 0) {
		cvFsError("cvFsGetVolumeInfo #1:illegal device name");
		return -1;
	}
	if (name == 0) {
		cvFsError("cvFsGetVolumeInfo #2:illegal volume name");
		return -1;
	}
	d = getDevice(dev);
	if (d == 0) {
		cvFsError("cvFsGetVolumeInfo #3:device not found");
		return -1;
	}
	memset(&vol, 0, sizeof(vol));
	vol.name = name;
	vol.prm = prm;
	if (d->OptFn1 != 0)
		return d->OptFn1(&vol, 5, 0, 0);
	return -1;
}

// Not in the image: unused, dropped by /OPT:REF.
void cvFsSetDefVol(const char *dev, const char *name)
{
	CVFS_DEV_IF *d;
	CVFS_VOLUME vol;
	if (dev == 0) {
		cvFsError("cvFsSetDefVol #1:illegal device name");
		return;
	}
	if (name == 0) {
		cvFsError("cvFsSetDefVol #2:illegal volume name");
		return;
	}
	d = getDevice(dev);
	if (d == 0) {
		cvFsError("cvFsSetDefVol #3:device not found");
		return;
	}
	memset(&vol, 0, sizeof(vol));
	vol.name = name;
	if (d->OptFn1 != 0)
		d->OptFn1(&vol, 6, 0, 0);
}

static Sint32 isNeedDevName(const char *name)
{
	CVFS_DEV_IF *dev = getDevice(name);
	if (dev != 0 && dev->OptFn1 != 0)
		return dev->OptFn1(0, 100, 0, 0);
	return 0;
}

// Address: 0x0013DF10
// Status: matching
static void addDevName(char *dev, char *file)
{
	if (dev == 0)
		dev = cvFsGetDefDev();
	if (isNeedDevName(dev) == 1) {
		strcpy(add_dev_tmp, file);
		sprintf(file, "%s:%s", dev, add_dev_tmp);
	}
}

// Address: 0x0013DF70
// Status: matching
static CVFS_DEV_IF *addDevice(char *name, CVFS_DEV_IF *(*func)(void))
{
	CVFS_DEV_IF *d;
	Sint32 i;
	toUpperStr(name);
	d = func();
	if (getDevice(name) == 0) {
		for (i = 0; i < 32; i++) {
			if (cvfs_tbl[i].name[0] == 0)
				break;
		}
		if (i == 32)
			return 0;
		cvfs_tbl[i].dev = d;
		memcpy(cvfs_tbl[i].name, name, strlen(name) + 1);
	}
	return d;
}

// Address: 0x0013E050
// Status: matching
void cvFsSetDefDev(char *name)
{
	Sint32 len;
	if (name == 0) {
		cvFsError("cvFsSetDefDev #1:illegal device name");
		return;
	}
	len = strlen(name);
	if (len == 0) {
		cvfs_defdev[0] = 0;
		return;
	}
	toUpperStr(name);
	if (isExistDev(name, len) == 1) {
		memcpy(cvfs_defdev, name, len + 1);
		return;
	}
	cvFsError("cvFsSetDefDev #2:unknown device name");
}

// Address: 0x0013E100
// Status: matching
static CVFS_DEV_IF *variousProc(char *dev, char *file, const char *path)
{
	CVFS_DEV_IF *d;
	if (dev[0] == 0) {
		getDefDev(dev);
		if (dev[0] == 0)
			return 0;
	}
	addDevName(dev, file);
	d = getDevice(dev);
	if (d == 0) {
		getDefDev(dev);
		d = getDevice(dev);
		if (d == 0)
			return 0;
		strcpy(file, path);
	}
	return d;
}

// Address: 0x0013E1A0
// Status: matching
// The error report is expanded at the first four of its calls here and called at the rest, which the
// compiler then joins behind the push of the message. Three of the four are in the image; the fourth is
// the test of the device name buffer, which is never null, so the compiler drops it and its message.
CVFS_HANDLE *cvFsOpen(const char *path, void *dir, Sint32 rw)
{
	char file[300];
	char dev[300];
	CVFS_HANDLE *h;
	if (path == 0) {
		cvFsError("cvFsOpen #1:illegal file name");
		return 0;
	}
	getDevName(dev, file, path);
	if (file[0] == 0) {
		cvFsError("cvFsOpen #1:illegal file name");
		return 0;
	}
	if (dev == 0) {
		cvFsError("cvFsOpen #2:illegal device name");
		return 0;
	}
	h = allocCvFsHn();
	if (h == 0) {
		cvFsError("cvFsOpen #3:failed handle alloced");
		return 0;
	}
	h->vtbl = variousProc(dev, file, path);
	if (h->vtbl == 0) {
		releaseCvFsHn(h);
		cvFsError("cvFsOpen #4:device not found");
		return 0;
	}
	if (h->vtbl->Open != 0) {
		h->obj = h->vtbl->Open(file, dir, rw);
		if (h->obj == 0) {
			releaseCvFsHn(h);
			cvFsError("cvFsOpen #6:open failed");
			return 0;
		}
	} else {
		releaseCvFsHn(h);
		cvFsError("cvFsOpen #5:vtbl error");
		return 0;
	}
	return h;
}

// Address: 0x0013E2B0
// Status: matching
// The error is reported at each of the two tests: the block stays inline after the second, and esi is saved early only.
Sint32 cvFsGetFileSize(const char *path)
{
	char file[300];
	char dev[300];
	CVFS_DEV_IF *d;
	if (path == 0) {
		cvFsError("cvFsGetFileSize #1:illegal file name");
		return 0;
	}
	getDevName(dev, file, path);
	if (file[0] == 0) {
		cvFsError("cvFsGetFileSize #1:illegal file name");
		return 0;
	}
	d = variousProc(dev, file, path);
	if (d == 0)
		cvFsError("cvFsGetFileSize #3:device not found");
	if (d->GetFileSize != 0)
		return d->GetFileSize(file);
	cvFsError("cvFsGetFileSize #4:vtbl error");
	return 0;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsGetFileSizeEx(const char *path, void *dir)
{
	char file[300];
	char dev[300];
	CVFS_DEV_IF *d;
	if (path == 0) {
		cvFsError("cvFsGetFileSizeEx #1:illegal file name");
		return 0;
	}
	getDevName(dev, file, path);
	if (file[0] == 0) {
		cvFsError("cvFsGetFileSizeEx #1:illegal file name");
		return 0;
	}
	d = variousProc(dev, file, path);
	if (d == 0)
		cvFsError("cvFsGetFileSizeEx #3:device not found");
	if (d->GetFileSizeEx != 0)
		return d->GetFileSizeEx(file, dir);
	cvFsError("cvFsGetFileSizeEx #4:vtbl error");
	return 0;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsChangeDir(const char *path)
{
	char dir[300];
	char dev[300];
	CVFS_DEV_IF *d;
	if (path == 0) {
		cvFsError("cvFsChangeDir #1:illegal directory name");
		return -1;
	}
	getDevName(dev, dir, path);
	if (dir[0] == 0) {
		cvFsError("cvFsChangeDir #1:illegal directory name");
		return -1;
	}
	d = variousProc(dev, dir, path);
	if (d == 0)
		cvFsError("cvFsChangeDir #3:device not found");
	if (d->ChangeDir != 0)
		return d->ChangeDir(dir);
	cvFsError("cvFsChangeDir #4:vtbl error");
	return -1;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsIsExistFile(const char *path)
{
	char file[300];
	char dev[300];
	CVFS_DEV_IF *d;
	getDevName(dev, file, path);
	if (file[0] == 0) {
		cvFsError("cvFsIsExistFile #1:illegal file name");
		return 0;
	}
	d = variousProc(dev, file, path);
	if (d == 0)
		cvFsError("cvFsIsExistFile #3:device not found");
	if (d->IsExistFile != 0)
		return d->IsExistFile(file);
	cvFsError("cvFsIsExistFile #4:vtbl error");
	return 0;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsGetNumFiles(const char *dev)
{
	CVFS_DEV_IF *d;
	CVFS_VOLUME vol;
	Sint32 len = strlen(dev);
	Sint32 i;
	for (i = 0; i < 32; i++) {
		if (strncmp(dev, cvfs_tbl[i].name, len) == 0) {
			d = cvfs_tbl[i].dev;
			if (isNeedDevName(dev)) {
				if (d != 0 && d->OptFn1 != 0) {
					vol.img = (void *)dev;
					return d->OptFn1(&vol, 4, 0, 0);
				}
			} else if (d != 0 && d->GetNumFiles != 0) {
				return d->GetNumFiles();
			}
		}
	}
	return 0;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsLoadDirInfo(const char *path, void *buf, Sint32 num)
{
	char dir[300];
	char dev[300];
	CVFS_DEV_IF *d;
	Sint32 ret = 0;
	getDevName(dev, dir, path);
	if (dev[0] == 0) {
		getDefDev(dev);
		if (dev[0] == 0) {
			cvFsError("cvFsIsExistFile #2:illegal device name");
			return 0;
		}
	}
	addDevName(dev, dir);
	d = getDevice(dev);
	if (d != 0 && d->LoadDirInfo != 0)
		ret = d->LoadDirInfo(path, buf, num);
	return ret;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsMakeDir(const char *path)
{
	char dir[36];
	char dev[36];
	CVFS_DEV_IF *d;
	if (path == 0) {
		cvFsError("cvFsMakeDir #1:illegal directory name");
		return -1;
	}
	getDevName(dev, dir, path);
	if (dir[0] == 0) {
		cvFsError("cvFsMakeDir #1:illegal directory name");
		return -1;
	}
	d = variousProc(dev, dir, path);
	if (d == 0)
		cvFsError("cvFsMakeDir #3:device not found");
	if (d->MakeDir != 0)
		return d->MakeDir(dir);
	cvFsError("cvFsMakeDir #4:vtbl error");
	return -1;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsRemoveDir(const char *path)
{
	char dir[300];
	char dev[300];
	CVFS_DEV_IF *d;
	if (path == 0) {
		cvFsError("cvFsRemoveDir #1:illegal directory name");
		return -1;
	}
	getDevName(dev, dir, path);
	if (dir[0] == 0) {
		cvFsError("cvFsRemoveDir #1:illegal directory name");
		return -1;
	}
	d = variousProc(dev, dir, path);
	if (d == 0)
		cvFsError("cvFsRemoveDir #3:device not found");
	if (d->RemoveDir != 0)
		return d->RemoveDir(dir);
	cvFsError("cvFsRemoveDir #4:vtbl error");
	return -1;
}

// Not in the image: unused, dropped by /OPT:REF.
Sint32 cvFsDeleteFile(const char *path)
{
	char file[300];
	char dev[300];
	CVFS_DEV_IF *d;
	if (path == 0) {
		cvFsError("cvFsDeleteFile #1:illegal file name");
		return -1;
	}
	getDevName(dev, file, path);
	if (file[0] == 0) {
		cvFsError("cvFsDeleteFile #1:illegal file name");
		return -1;
	}
	d = variousProc(dev, file, path);
	if (d == 0)
		cvFsError("cvFsDeleteFile #3:device not found");
	if (d->DeleteFile != 0)
		return d->DeleteFile(file);
	cvFsError("cvFsDeleteFile #4:vtbl error");
	return -1;
}

// Address: 0x0013E390
// Status: matching
void cvFsAddDev(char *name, CVFS_DEV_IF *(*func)(void), void *unused)
{
	CVFS_DEV_IF *d;
	(void)cvfs_build;
	if (name == 0) {
		cvFsError("cvFsAddDev #1:illegal device name");
		return;
	}
	if (func == 0) {
		cvFsError("cvFsAddDev #2:illegal I/F func name");
		return;
	}
	d = addDevice(name, func);
	if (d == 0) {
		cvFsError("cvFsAddDev #3:failed added a device");
		return;
	}
	if (d->EntryErrFunc != 0)
		d->EntryErrFunc(cvFsCallUsrErrFn, 0);
}

// Address: 0x00261108
char cvfs_defdev[16] = {0};

// Address: 0x00261118
CVFS_HANDLE cvfs_obj[40] = {0};

// Address: 0x00261258
char add_dev_tmp[304] = {0};

// Address: 0x00261388
CVFS_DEV cvfs_tbl[32] = {0};

// Address: 0x00261588
void (*cvfs_errfn)() = 0;

// Address: 0x0026158C
void * cvfs_errobj = 0;

// Address: 0x00261590
Sint32 cvfs_init_cnt = 0;
