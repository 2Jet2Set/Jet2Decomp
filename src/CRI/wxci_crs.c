// CompileFlags: /O2 /Gy
/* CRI wxCi's lock: wxci_crs.obj of the CRI ADX library. The lock is the server manager's (SVM_Lock and SVM_Unlock
   of svm.c), which raises the thread that holds it to priority 15. wxCrsForceUnlock gives back every lock the thread
   holds and returns how many, wxCrsRestoreLock takes that many again. */
#include "cri_ext.h"

extern void SVM_Lock(void);
extern void SVM_Unlock(void);
extern int __stdcall GetThreadPriority(void *thread);
// Layout: stand-in (a made-up local function standing in for the SDK's GetCurrentThread)
static void *GetCurrentThread(void)
{
	return (void *)-2;
}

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

// Address: 0x001437B0
// Status: matching
// Releases the lock until the current thread priority leaves 15; returns the
// number of unlocks, which wxCrsRestoreLock undoes. The test of the unsigned n is always
// true (the original's own defect): it is what keeps the loop from being rotated.
Sint32 wxCrsForceUnlock(void)
{
	Uint32 n;
	for (n = 0; n >= 0; n++) {
		if (GetThreadPriority(GetCurrentThread()) != 15)
			break;
		SVM_Unlock();
	}
	return n;
}

// Address: 0x001437D0
// Status: matching
// Takes the lock n times.
void wxCrsRestoreLock(Sint32 n)
{
	while (n > 0) {
		SVM_Lock();
		n--;
	}
}
