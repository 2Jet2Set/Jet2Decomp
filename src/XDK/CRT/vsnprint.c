// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
// LinkBefore: XDK/CRT/closeall.c
/* _vsnprintf, stdio/vsnprint.c (vsprintf.c compiled with _COUNT_): libcmt's vsnprint.obj. The image keeps none of it: unused, dropped by /OPT:REF. */
#include "fold_vsnprint.h"
#include <stdarg.h>
#include <stdio.h>
#include "internal.h"
#include "file2.h"

// Not in the image: unused, dropped by /OPT:REF (in libcmt's vsnprint.obj).
int __cdecl _vsnprintf(char *string, size_t count, const char *format, va_list ap) {
    FILE str;
    FILE *outfile = &str;
    int retval;

    outfile->_cnt = (int)count;
    outfile->_flag = _IOWRT | _IOSTRG;
    outfile->_ptr = outfile->_base = string;
    retval = _output(outfile, format, ap);
    if (string != NULL)
        _putc_lk('\0', outfile);
    return retval;
}
