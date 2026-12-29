// CompileFlags: /O2 /Gy
/* CRI ADX's setup for the Xbox, the file system devices and the sound: adx_suxb.obj of the CRI ADX library. */
#include "cri_ext.h"

// Address: 0x0013AF10
// Status: matching
void adxxb_err_dvd(void *obj, Char8 *msg)
{
	ADXERR_CallErrFunc1(msg);
}

// Address: 0x0013AF20
// Status: matching
void ADXXB_SetupDvdFs(Sint32 *sprmd)
{
	cvFsEntryErrFunc(adxxb_err_dvd, 0);
	cvFsAddDev("MFS", mfCiGetInterface, 0);
	cvFsAddDev("WX", wxCiGetInterface, 0);
	cvFsSetDefDev("WX");
	if (sprmd != 0)
		wxCiSetRootDir(*sprmd);
	else
		wxCiSetRootDir(0);
	ADXFIC_Init();
}

// Address: 0x0013AF90
// Status: matching
void ADXXB_ShutdownDvdFs(void)
{
	ADXFIC_Finish();
	cvFsFinish();
}

// Address: 0x0013AFA0
// Status: matching
void ADXXB_SetupSound(Sint32 ds)
{
	mwRnaSetupSnd(0, ds);
}
