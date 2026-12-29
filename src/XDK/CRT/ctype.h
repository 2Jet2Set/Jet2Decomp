/* JSRF Decompilation: XDK/CRT/ctype.h
The runtime's own ctype.h: the XDK's, with what its copy leaves out. The character tests are macros in the multithread
build too, and the tests and conversions of the C locale go without the locale's.
*/

#include <ctype.h>

#ifndef _INC_CTYPE_CRT
#define _INC_CTYPE_CRT

#undef isdigit
#undef isspace
#define isdigit(_c)     (MB_CUR_MAX > 1 ? _isctype(_c,_DIGIT) : __chvalidchk(_c, _DIGIT))
#define isspace(_c)     (MB_CUR_MAX > 1 ? _isctype(_c,_SPACE) : __chvalidchk(_c, _SPACE))

#define __ascii_isalpha(_c)     ( __chvalidchk(_c, _ALPHA) )
#define __ascii_isdigit(_c)     ( __chvalidchk(_c, _DIGIT) )

#define __ascii_toupper(_c)     ( (((_c) >= 'a') && ((_c) <= 'z')) ? ((_c) - 'a' + 'A') : (_c) )
#define __ascii_towlower(_c)    ( (((_c) >= L'A') && ((_c) <= L'Z')) ? ((_c) - L'A' + L'a') : (_c) )

#endif
