/* What a device gives CRI's file system front end (cvFs): the functions it calls for the device and for each file
   the device opened. The members are named after the cvFs function that calls each. */
#ifndef CRI_CVFS_H
#define CRI_CVFS_H

#include "cri.h"

typedef struct {
	void (*ExecServer)(void);
	void (*EntryErrFunc)(void (*func)(), void *obj);
	Sint32 (*GetFileSize)(const char *fname);
	Sint32 (*GetFreeSize)();
	void *(*Open)(const char *fname, void *dir, Sint32 rw);
	void (*Close)(void *hn);
	Sint32 (*Seek)(void *hn, Sint32 ofst, Sint32 mode);
	Sint32 (*Tell)(void *hn);
	Sint32 (*ReqRd)(void *hn, Sint32 nsct, void *buf);
	Sint32 (*ReqWr)();
	void (*StopTr)(void *hn);
	Sint32 (*GetStat)(void *hn);
	Sint32 (*GetSctLen)(void *hn);
	void (*SetSctLen)(void *hn, Sint32 len);
	Sint32 (*GetNumTr)(void *hn);
	Sint32 (*ChangeDir)();
	Sint32 (*IsExistFile)();
	Sint32 (*GetNumFiles)();
	Sint32 (*LoadDirInfo)();
	Sint32 (*GetMaxByteRate)();
	Sint32 (*MakeDir)();
	Sint32 (*RemoveDir)();
	Sint32 (*DeleteFile)();
	Sint32 (*GetFileSizeEx)();
	Sint32 (*OptFn1)(void *hn, Sint32 fn, Sint32 prm1, Sint32 prm2);
	Sint32 (*OptFn2)();
} CVFS_DEV_IF;

#endif
