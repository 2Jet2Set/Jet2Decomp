// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
// LinkBefore: XDK/CRT/osfinfo.c
/* vswprintf and _vscwprintf, stdio/vswprint.c: libcmt's
   vswprint.obj. The image keeps none of it: unused, dropped by /OPT:REF. */
#include "fold_vswprint.h"
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include "internal.h"
#include "file2.h"

#define MAXSTR INT_MAX

// Not in the image: unused, dropped by /OPT:REF (in libcmt's vswprint.obj).
int __cdecl vswprintf(wchar_t *string, const wchar_t *format, va_list ap) {
    FILE str;
    FILE *outfile = &str;
    int retval;

    outfile->_flag = _IOWRT | _IOSTRG;
    outfile->_ptr = outfile->_base = (char *)string;
    outfile->_cnt = MAXSTR;
    retval = _woutput(outfile, format, ap);
    _putc_lk('\0', outfile);
    _putc_lk('\0', outfile);
    return retval;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's vswprint.obj).
int __cdecl _vscwprintf(const wchar_t *format, va_list ap) {
    FILE str;
    FILE *outfile = &str;
    int retval;

    outfile->_cnt = MAXSTR;
    outfile->_flag = _IOWRT | _IOSTRG;
    outfile->_ptr = outfile->_base = NULL;
    retval = _woutput(outfile, format, ap);
    return retval;
}
