// CompileFlags: /O2 /Gy
/* CRI wxCi's lock: wxci_crs.obj of the CRI ADX library. The lock is the server manager's (SVM_Lock and SVM_Unlock
   of svm.c), which raises the thread that holds it to the highest priority. wxCrsForceUnlock gives back every lock the
   thread holds and returns how many, wxCrsRestoreLock takes that many again. */
#include <xtl.h>
#include "cri_ext.h"

extern void SVM_Lock(void);
extern void SVM_Unlock(void);

// Address: 0x00143790
// Status: matching
void wxCrsLock(void)
{
	SVM_Lock();
}

// Address: 0x001437A0
// Status: matching
void wxCrsUnlock(void)
{
	SVM_Unlock();
}

Sint32 wxCrsIsLocked(void)
{
	return GetThreadPriority(GetCurrentThread()) == THREAD_PRIORITY_TIME_CRITICAL;
}

// Address: 0x001437B0
// Status: matching
// Releases every lock the current thread holds and returns how many there were, which wxCrsRestoreLock takes
// again. The test of the unsigned n is always true: it keeps the loop from being rotated.
Sint32 wxCrsForceUnlock(void)
{
	Uint32 n;
	for (n = 0; n >= 0; n++) {
		if (wxCrsIsLocked() != 1)
			break;
		wxCrsUnlock();
	}
	return n;
}

// Address: 0x001437D0
// Status: matching
void wxCrsRestoreLock(Sint32 n)
{
	Sint32 i;
	for (i = 0; i < n; i++)
		wxCrsLock();
}
