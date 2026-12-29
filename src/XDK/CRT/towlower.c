// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
// LinkBefore: XDK/CRT/unhandld.cpp
/* towlower. convert/towlower.c (_XBOX, single-thread: the C locale handle selects
   the ASCII fold, a wide character below 256 is tested with iswupper, the locale API paths are absent). libcmt's
   towlower.obj; the image keeps none of it: unused, dropped by /OPT:REF. */
#include "ctype.h"
#include "setlocal.h"

// Not in the image: unused, dropped by /OPT:REF (in libcmt's towlower.obj).
wchar_t __cdecl towlower(wchar_t c) {
    if (c == WEOF)
        return c;

    if (__lc_handle[LC_CTYPE] == _CLOCALEHANDLE)
        return __ascii_towlower(c);

    if (c < 256) {
        if (!iswupper(c)) {
            return c;
        }
    }

    return c;
}
