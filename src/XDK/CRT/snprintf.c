// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _snprintf, stdio/snprintf.c (sprintf.c compiled with _COUNT_). */
#include <stdarg.h>
#include <stdio.h>
#include "internal.h"
#include "file2.h"

// Address: 0x0017d242
// Status: matching
int __cdecl _snprintf(char *string, size_t count, const char *format, ...) {
    FILE str;
    FILE *outfile = &str;
    va_list arglist;
    int retval;

    va_start(arglist, format);
    outfile->_cnt = (int)count;
    outfile->_flag = _IOWRT | _IOSTRG;
    outfile->_ptr = outfile->_base = string;
    retval = _output(outfile, format, arglist);
    if (string != NULL)
        _putc_lk('\0', outfile);
    return retval;
}
