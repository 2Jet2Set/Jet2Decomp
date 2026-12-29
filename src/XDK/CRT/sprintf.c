// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* sprintf, stdio/sprintf.c. */
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include "internal.h"
#include "file2.h"

#define MAXSTR INT_MAX

// Address: 0x0017cac9
// Status: matching
int __cdecl sprintf(char *string, const char *format, ...) {
    FILE str;
    FILE *outfile = &str;
    va_list arglist;
    int retval;

    va_start(arglist, format);
    outfile->_cnt = MAXSTR;
    outfile->_flag = _IOWRT | _IOSTRG;
    outfile->_ptr = outfile->_base = string;
    retval = _output(outfile, format, arglist);
    if (string != NULL)
        _putc_lk('\0', outfile);
    return retval;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's sprintf.obj).
int __cdecl _scprintf(const char *format, ...) {
    FILE str;
    FILE *outfile = &str;
    va_list arglist;
    int retval;

    va_start(arglist, format);
    outfile->_cnt = MAXSTR;
    outfile->_flag = _IOWRT | _IOSTRG;
    outfile->_ptr = outfile->_base = NULL;
    retval = _output(outfile, format, arglist);
    return retval;
}
