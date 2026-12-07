// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* wctomb: wide character to single-byte character, Xbox build (no locale
   tables). convert/wctomb.c. */
#include <stdlib.h>
#include <errno.h>

// Address: 0x0018167c
// Status: matching
int __cdecl wctomb(char *s, wchar_t wchar) {
    if (!s)
        return 0;
    if (wchar > 255) {
        errno = EILSEQ;
        return -1;
    }
    *s = (char)wchar;
    return sizeof(char);
}
