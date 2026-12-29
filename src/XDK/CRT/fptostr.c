// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* _fptostr. convert/_fptostr.c: turns the
   digit string of a STRFLT into a buffer of the requested digit count with
   rounding. */
#include <string.h>
#include "cv.h"

// Address: 0x00180afc
// Status: matching
void __cdecl _fptostr(char *buf, int digits, STRFLT pflt) {
    char *pbuf = buf;
    char *mantissa = pflt->mantissa;

    /* The first digit is '0' and takes the carry of a rounding overflow. */
    *pbuf++ = '0';

    while (digits > 0) {
        *pbuf++ = (*mantissa) ? *mantissa++ : (char)'0';
        digits--;
    }
    *pbuf = '\0';

    /* Round only if the rounding digit is part of the output. */
    if (digits >= 0 && *mantissa >= '5') {
        pbuf--;
        while (*pbuf == '9')
            *pbuf-- = '0';
        *pbuf += 1;
    }

    if (*buf == '1') {
        /* Rounding overflowed into the leading digit. */
        pflt->decpt++;
    } else {
        /* Drop the unused overflow digit. */
        memmove(buf, buf + 1, strlen(buf + 1) + 1);
    }
}
