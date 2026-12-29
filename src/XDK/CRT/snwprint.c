// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _snwprintf, stdio/snwprint.c (swprintf.c compiled with _COUNT_). */
#include <stdarg.h>
#include <stdio.h>
#include "internal.h"
#include "file2.h"

// Address: 0x0017d418
// Status: matching
int __cdecl _snwprintf(wchar_t *string, size_t count, const wchar_t *format, ...) {
    FILE str;
    FILE *outfile = &str;
    va_list arglist;
    int retval;

    va_start(arglist, format);
    outfile->_flag = _IOWRT | _IOSTRG;
    outfile->_ptr = outfile->_base = (char *)string;
    outfile->_cnt = (int)count * sizeof(wchar_t);
    retval = _woutput(outfile, format, arglist);
    _putc_lk('\0', outfile);
    _putc_lk('\0', outfile);
    return retval;
}
