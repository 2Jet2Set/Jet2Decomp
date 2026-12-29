// CompileFlags: /O2 /Gy
// LinkBefore: CRI/mw_rnaer.c
/* CRI's renderer lock: mw_rnacs.obj of the CRI ADX library. The linker folds the lock into wxCrsLock, the unlock into
   wxCrsUnlock, and the other two with the other empty functions. */
#include "cri_ext.h"

extern void SVM_Lock(void);
extern void SVM_Unlock(void);

void mwRnaInitCs(void)
{
}

void mwRnaFinishCs(void)
{
}

void mwRnaLockCs(Sint32 *lock)
{
	SVM_Lock();
}

void mwRnaUnlockCs(Sint32 *lock)
{
	SVM_Unlock();
}
