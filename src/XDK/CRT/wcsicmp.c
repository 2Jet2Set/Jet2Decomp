// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
// LinkBefore: XDK/CRT/strtol.c
/* _wcsicmp. string/wcsicmp.c (_XBOX, single-thread locale test: the C locale
   handle selects the ASCII case fold). libcmt's wcsicmp.obj; the image keeps none of it: unused, dropped by
   /OPT:REF. */
#include "fold_wcsicmp.h"
#include <ctype.h>
#include <string.h>
#include "setlocal.h"
// Layout: stand-in (a macro of the runtime's own ctype.h, which the XDK's copy leaves out, written out in the file)
#define __ascii_towlower(c)     ( (((c) >= L'A') && ((c) <= L'Z')) ? ((c) - L'A' + L'a') : (c) )

// Not in the image: unused, dropped by /OPT:REF (in libcmt's wcsicmp.obj).
int __cdecl _wcsicmp(const wchar_t *dst, const wchar_t *src) {
    wchar_t f, l;

    if (__lc_handle[LC_CTYPE] == _CLOCALEHANDLE) {
        do {
            f = __ascii_towlower(*dst);
            l = __ascii_towlower(*src);
            dst++;
            src++;
        } while ((f) && (f == l));
    } else {
        do {
            f = towlower((unsigned short)(*(dst++)));
            l = towlower((unsigned short)(*(src++)));
        } while ((f) && (f == l));
    }

    return (int)(f - l);
}
