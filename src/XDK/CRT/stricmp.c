// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* _stricmp. string/stricmp.c (_XBOX,
   single-thread locale test: the C locale handle selects __ascii_stricmp). */
#include <string.h>
#include <ctype.h>
#include "setlocal.h"

int __cdecl __ascii_stricmp(const char *, const char *);

// Address: 0x0017d488
// Status: matching
int __cdecl _stricmp(const char *dst, const char *src) {
    int f, l;

    if (__lc_handle[LC_CTYPE] == _CLOCALEHANDLE) {
        return __ascii_stricmp(dst, src);
    } else {
        do {
            f = tolower((unsigned char)(*(dst++)));
            l = tolower((unsigned char)(*(src++)));
        } while (f && (f == l));
    }
    return (f - l);
}
