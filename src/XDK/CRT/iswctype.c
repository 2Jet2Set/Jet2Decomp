// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
// LinkBefore: XDK/CRT/flswbuf.c
/* iswctype and is_wctype. convert/iswctype.c (_XBOX, single-thread: only the
   table of _pwctype is consulted, a wide character of 256 or more has no class). libcmt's iswctype.obj; the image
   keeps none of it: unused, dropped by /OPT:REF. */
#include "fold_iswctype.h"
#include <ctype.h>

// Not in the image: unused, dropped by /OPT:REF (in libcmt's iswctype.obj).
int __cdecl iswctype(wchar_t c, wctype_t mask) {
    wint_t d;

    if (c == WEOF)
        d = 0;
    else if (c < 256)
        d = _pwctype[c];
    else
        d = 0;

    return (int)(d & mask);
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's iswctype.obj).
int __cdecl is_wctype(wchar_t c, wctype_t mask) {
    return iswctype(c, mask);
}
