/* JSRF Decompilation: XDK/CRT/setlocal.h
The part of the CRT's internal setlocal.h that the _XBOX build uses: the handle of each locale category, which stays
the C locale's (nlsdata2.c), and the test of it that picks the ASCII paths.
*/

#ifndef _INC_SETLOCAL
#define _INC_SETLOCAL

#include <locale.h>

#ifdef __cplusplus
extern "C" {
#endif

#define _CLOCALEHANDLE 0        /* the handle of the C locale */

extern unsigned int __lc_handle[LC_MAX - LC_MIN + 1];
extern unsigned int __lc_codepage;

extern char __decimal_point[];          /* the locale's decimal point (nlsdata1.c) */

#ifdef __cplusplus
}
#endif

#endif
