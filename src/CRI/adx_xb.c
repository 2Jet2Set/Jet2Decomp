// CompileFlags: /O2 /Gy
/* The server function that CRI ADX for the Xbox registers: adx_xb.obj of the CRI ADX library. */
#include "cri_ext.h"

extern void ADXT_ExecServer(void);

// Address: 0x0026173C
Sint32 adxxb_exec_svr = 0;

// Address: 0x00141F10
// Status: matching
// Server callback (SVM id 2) that runs the ADXT server, guarded against re-entry.
Sint32 ADXXB_ExecServerEx(void *obj)
{
	if (adxxb_exec_svr == 0) {
		adxxb_exec_svr = 1;
		ADXT_ExecServer();
		adxxb_exec_svr = 0;
	}
	return 0;
}
