// CompileFlags: /O2 /Ob0 /Gy
/* CRI's linked stream control (LSC): lsc_crs.obj of the CRI ADX library. The lock and unlock of its critical
   section, which are SJCRS's. */
#include "fold_lsc_crs.h"
#include "cri_lsc.h"

extern void SJCRS_Lock(void);
extern void SJCRS_Unlock(void);

// Address: 0x00142F00
// Status: matching
// Forwards to the SJCRS critical section lock (LSC lock).
void LSC_LockCrs(Sint32 *lock)
{
	SJCRS_Lock();
}

// Address: 0x00142F10
// Status: matching
// Forwards to the SJCRS critical section unlock (LSC unlock).
void LSC_UnlockCrs(Sint32 *lock)
{
	SJCRS_Unlock();
}
