// CompileFlags: /O2 /Gy
/* The setup and teardown of the file-system devices, one call each. ADXXB_SetupDvdFs and ADXXB_ShutdownDvdFs
   (adx_suxb.c) call them: adx_fic.obj of the CRI ADX library. */
#include "fold_adx_fic.h"
#include "cri_ext.h"

extern void wxFicInit(void);
extern void wxFicFinish(void);

// Address: 0x001400F0
// Status: matching
void ADXFIC_Init(void)
{
	wxFicInit();
}

// Address: 0x00140100
// Status: matching
void ADXFIC_Finish(void)
{
	wxFicFinish();
}
