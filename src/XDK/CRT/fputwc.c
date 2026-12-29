// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _putwc_lk: store one wide character in a stream, translating to multibyte
   for text-mode files. stdio/fputwc.c
   (multithread build; fputwc and putwc are not present in the 4134 XBE). */
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include "internal.h"
#include "file2.h"
#include "msdos.h"
#include "mtdll.h"

// Address: 0x00181745
// Status: matching
wint_t __cdecl _putwc_lk(wchar_t ch, FILE *str) {
    if (!(str->_flag & _IOSTRG) && (_osfile_safe(_fileno(str)) & FTEXT)) {
        int size, i;
        char mbc[MB_LEN_MAX];

        if ((size = wctomb(mbc, ch)) == -1) {
            errno = EILSEQ;
            return WEOF;
        }
        for (i = 0; i < size; i++) {
            if (_putc_lk(mbc[i], str) == EOF)
                return WEOF;
        }
        return (wint_t)(0xffff & ch);
    }
    if ((str->_cnt -= sizeof(wchar_t)) >= 0)
        return (wint_t)(0xffff & (*((wchar_t *)(str->_ptr))++ = (wchar_t)ch));
    else
        return (wint_t)_flswbuf(ch, str);
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's fputwc.obj).
wint_t __cdecl fputwc(wchar_t ch, FILE *str) {
    FILE *stream;
    wint_t retval;

    /* Init stream pointer */
    stream = str;

    _lock_str(stream);
    __try {
        retval = _putwc_lk(ch, stream);
    } __finally {
        _unlock_str(stream);
    }

    return (retval);
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's fputwc.obj).
#undef putwc
wint_t __cdecl putwc(wchar_t ch, FILE *str) {
    return fputwc(ch, str);
}
