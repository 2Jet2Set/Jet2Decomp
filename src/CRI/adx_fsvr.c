// CompileFlags: /O2 /Gy
// LinkBefore: CRI/cri_cvfs.c
/* CRI ADX's file system server (adx_fsvr.obj of the CRI ADX library). ADXT_ExecServer does the same steps itself.
   The link keeps only its .bss, the step the server is in. */
#include "cri_ext.h"

extern void ADXSTM_ExecServer(void);
extern void cvFsExecServer(void);
extern void ADXF_ExecServer(void);

// Address: 0x00261100
Sint32 adxt_fssvr_enter_cnt = 0;

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_fsvr.obj).
void ADXT_ExecFsSvr(void)
{
	ADXCRS_Lock();
	if (adxt_fssvr_enter_cnt != 0) {
		ADXCRS_Unlock();
		return;
	}
	ADXCRS_Unlock();
	adxt_fssvr_enter_cnt = 1;
	ADXSTM_ExecServer();
	adxt_fssvr_enter_cnt = 2;
	cvFsExecServer();
	adxt_fssvr_enter_cnt = 5;
	ADXSTM_ExecServer();
	adxt_fssvr_enter_cnt = 6;
	ADXF_ExecServer();
	adxt_fssvr_enter_cnt = 0;
}

// Not in the image: unused, dropped by /OPT:REF (in CRI's adx_fsvr.obj).
Sint32 ADXT_IsActiveFsSvr(void)
{
	return 0;
}
