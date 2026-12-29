// CompileFlags: /O2 /Gy
/* CRI SJ's critical section (SJCRS): the lock counter that the SJ objects share (SJRBF, SJMEM and SJUNI lock
   around their list updates). The outermost Lock and Unlock test the volatile counter where CRI's later library takes
   and gives back the SVM lock; in the game nothing stands behind the tests. */
#include "cri_ext.h"

extern volatile Sint32 sjcrs_lvl;

// Address: 0x001434D0
// Status: matching
void SJCRS_Lock(void)
{
	if (sjcrs_lvl == 0) {
	}
	sjcrs_lvl++;
}

// Address: 0x001434F0
// Status: matching
void SJCRS_Unlock(void)
{
	if (--sjcrs_lvl == 0) {
	}
}

// Address: 0x00261784
volatile Sint32 sjcrs_lvl = 0;

// Address: 0x00261788
Sint32 sjcrs_msk = 0;
