// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* vsprintf, stdio/vsprintf.c. */
#include "fold_vsprintf.h"
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include "internal.h"
#include "file2.h"

#define MAXSTR INT_MAX

// Address: 0x0017ce68
// Status: matching
int __cdecl vsprintf(char *string, const char *format, va_list ap) {
    FILE str;
    FILE *outfile = &str;
    int retval;

    outfile->_cnt = MAXSTR;
    outfile->_flag = _IOWRT | _IOSTRG;
    outfile->_ptr = outfile->_base = string;
    retval = _output(outfile, format, ap);
    if (string != NULL)
        _putc_lk('\0', outfile);
    return retval;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's vsprintf.obj).
int __cdecl _vscprintf(const char *format, va_list ap) {
    FILE str;
    FILE *outfile = &str;
    int retval;

    outfile->_cnt = MAXSTR;
    outfile->_flag = _IOWRT | _IOSTRG;
    outfile->_ptr = outfile->_base = NULL;
    retval = _output(outfile, format, ap);
    return retval;
}
