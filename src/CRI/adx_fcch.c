// CompileFlags: /O2 /Gy
// LinkBefore: CRI/adx_fini.c
/* The cache control of a file read into memory: adx_fcch.obj of the CRI ADX library. The Xbox keeps its cache
   coherent, so there is nothing to do; the linker folds it with the other empty functions. */
#include "cri.h"

void ADXF_Ocbi(Sint8 *buf, Sint32 bsize)
{
}
