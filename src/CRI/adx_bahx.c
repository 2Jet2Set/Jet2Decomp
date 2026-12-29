// CompileFlags: /O2 /Gy
/* CRI ADXB AHX support: the decoder is a separate library, reached through the hooks it sets. */
#include "cri_ext.h"
#include "cri_adxb.h"

// Address: 0x0026A480
void (*ahxexecfunc)(ADXB_OBJ *b);

// Address: 0x0026A484
void (*ahxsetsjifunc)(Sint32 arg);

// Address: 0x00142EA0
// Status: matching
void ADXB_SetAhxInSj(ADXB_OBJ *b)
{
	if (b->ahxinsj != 0)
		ahxsetsjifunc(b->ahxinsj);
}

// Address: 0x00142EC0
// Status: matching
void ADXB_SetAhxDecSmpl(ADXB_OBJ *b, Sint32 n)
{
	b->maxdecsmpl = n;
	b->maxdecblk = n / 0x60;
}

// Address: 0x00142EF0
// Status: matching
void ADXB_ExecOneAhx(ADXB_OBJ *b)
{
	ahxexecfunc(b);
}
