/* Declarations of ADX library functions and globals shared between the
   objects under src/CRI. */
#ifndef CRI_EXT_H
#define CRI_EXT_H
#include "cri_cvfs.h"

extern void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)

extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void LSC_Destroy(void *lsc);
extern void ADXRNA_Destroy(ADXRNA rna);
extern void ADXSJD_Destroy(ADXSJD sjd);
extern void ADXAMP_Destroy(ADXAMP amp);
extern SJ SJRBF_Create(void *buf, Sint32 len, Sint32 xlen);
extern ADXSJD ADXSJD_Create(SJ sjf, Sint32 maxnch, SJ *sjo);
extern void ADXERR_CallErrFunc2(const char *msg, const char *path);
extern void ADXERR_CallErrFunc1(const char *msg);
extern void cvFsEntryErrFunc(void (*func)(void *obj, Char8 *msg), void *obj);
extern void cvFsAddDev(char *name, CVFS_DEV_IF *(*func)(void), void *obj);
extern void cvFsSetDefDev(char *name);
extern CVFS_DEV_IF *mfCiGetInterface(void);
extern CVFS_DEV_IF *wxCiGetInterface(void);
extern void wxCiSetRootDir(char *dir);
extern void ADXFIC_Init(void);
extern void ADXFIC_Finish(void);
extern void cvFsFinish(void);
struct _mwsnd_lib_if;
extern void mwRnaSetupSnd(struct _mwsnd_lib_if *iface, void *obj);
extern void ADXCRS_Init(void);
extern void SJUNI_Init(void);
extern void SJRBF_Init(void);
extern void SJMEM_Init(void);
extern void ADXERR_Init(void);
extern void ADXERR_Finish(void);
extern void ADXSJD_Init(void);
extern void ADXF_Init(void);
extern void ADXRNA_Init(void);
extern void LSC_Init(void);
extern Sint32 ADXXB_ExecServerEx(void *obj);
extern Sint32 SVM_SetCbSvr(Sint32 id, void (*func)(void *obj), void *obj);
extern void SVM_DelCbSvr(Sint32 id, Sint32 handle);
extern void ADXRNA_Finish(void);
extern void ADXF_Finish(void);
extern void LSC_Finish(void);
extern void SVM_Finish(void);
extern void ADXSJD_Finish(void);
extern void SJMEM_Finish(void);
extern void SJRBF_Finish(void);
extern void SJUNI_Finish(void);
extern Sint32 adxt_init_cnt;
extern Sint32 adxt_svr_id;
extern Sint32 adxt_vsync_svr_flag;

#endif
