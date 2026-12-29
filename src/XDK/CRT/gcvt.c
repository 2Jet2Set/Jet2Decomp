// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* _gcvt. convert/gcvt.c (multithread
   build: _fltout2 with caller-supplied buffers). */
#include "fold_gcvt.h"
#include <stdlib.h>
#include "cv.h"
#include "setlocal.h"

// Address: 0x0017d561
// Status: matching
char *__cdecl _gcvt(double value, int ndec, char *buf) {
    struct _strflt strfltstruct;
    char resultstring[21];
    STRFLT string;
    int magnitude;
    char *rc;
    char *str;
    char *stop;
    DOUBLE *pdvalue = (DOUBLE *)&value;

    string = _fltout2(*pdvalue, &strfltstruct, resultstring);
    magnitude = string->decpt - 1;
    if (magnitude < -1 || magnitude > ndec - 1)
        rc = str = _cftoe(&value, buf, ndec - 1, 0);
    else
        rc = str = _cftof(&value, buf, ndec - string->decpt);
    while (*str && *str != *__decimal_point)
        str++;
    if (*str++) {
        while (*str && *str != 'e')
            str++;
        stop = str--;
        while (*str == '0')
            str--;
        while (*++str = *stop++)
            ;
    }
    return (rc);
}
