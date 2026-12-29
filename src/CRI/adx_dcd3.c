// CompileFlags: /O2 /Gy
/* CRI ADX's decoders to floating point: adx_dcd3.obj of the CRI ADX library. The link keeps only its .bss, the setting
   that ADX_DecodeSte3 (adx_dcd4.c) goes by too. */
#include "cri.h"

// Address: 0x002615B0
Sint32 adx_decode_output_mono_flag = 0;
