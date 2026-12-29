// CompileFlags: /O2 /Gy
/* Two forwarding stubs between sj_mem (ends 0x1400D3) and wxci (starts 0x140110),
   called as the setup and teardown of the file-system devices (ADXXB_SetupDvdFs and
   ADXXB_ShutdownDvdFs). No string or datum names the object, so it keeps its address name.
   Written from the disassembly. */
#include "fold_adx_wxfic.h"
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
