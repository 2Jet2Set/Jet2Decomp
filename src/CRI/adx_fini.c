// CompileFlags: /O2 /Gy
/* The initialization of the ADXF library: its version string, read so that the linker keeps it, and the reference count. */
#include "cri_adxf.h"

extern void ADXF_CloseAll(void);
extern Sint32 adxf_init_cnt;
extern char * const volatile adxf_build;

// Address: 0x0026BC20
Sint32 adxf_ldptnw_ptid;

// Address: 0x0026BC40
ADXF_CMD_HSTRY adxf_cmd_hstry[256];

// Address: 0x0026CC40
Sint32 adxf_hstry_no;

// Address: 0x0026CC44
Sint32 adxf_ocbi_fg;

// Address: 0x0026CC60
Uint16 adxf_cmd_ncall[16];

// Address: 0x0026CC80
ADXF adxf_ldptnw_hn;

// Address: 0x0026CC84
Sint32 adxf_flno;

// Address: 0x0026CCA0
ADXF_PTINFO *adxf_ptinfo[256];

// Address: 0x0026D0A0
ADX_FS adxf_obj[16];

// Address: 0x00141FE0
// Status: matching
void ADXF_Init(void)
{
	(void)adxf_build;
	if (adxf_init_cnt == 0) {
		memset(adxf_obj, 0, sizeof(adxf_obj));
		memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
		memset(adxf_cmd_hstry, 0xff, sizeof(adxf_cmd_hstry));
		memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
		adxf_hstry_no = 0;
		adxf_ocbi_fg = 0;
		adxf_flno = 0;
		adxf_ldptnw_hn = 0;
		adxf_ldptnw_ptid = -1;
	}
	adxf_init_cnt++;
}

// Address: 0x00142060
// Status: matching
void ADXF_Finish(void)
{
	adxf_init_cnt--;
	if (adxf_init_cnt == 0) {
		ADXF_CloseAll();
		memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
		adxf_ldptnw_hn = 0;
		adxf_flno = 0;
		adxf_ocbi_fg = 0;
		adxf_hstry_no = 0;
		memset(adxf_cmd_hstry, 0xff, sizeof(adxf_cmd_hstry));
		memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
		memset(adxf_obj, 0, sizeof(adxf_obj));
		adxf_ldptnw_ptid = -1;
	}
}

// Address: 0x001DFF80
char * const volatile adxf_build = "\nADXF/XB Ver.6.21 Build:Dec 10 2001 17:51:30\n";

// Address: 0x00261744
Sint32 adxf_init_cnt = 0;
