// CompileFlags: /O2 /Gy
/* CRI SJ critical section (sj_crs): the lock nesting counter shared by the
   SJ chunk objects (SJRBF, SJMEM, SJUNI call Lock/Unlock around list
   updates). The outermost Lock and Unlock test the volatile counter where
   CRI's later library takes and gives back the SVM lock; the XBE build has
   nothing behind the tests. Written from the disassembly. */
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
