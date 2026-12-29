/* JSRF Decompilation: XDK/CRT/fltintrn.h
The table through which the formatted output calls the conversions of floating-point numbers, so that a program without
floating point links none.
*/

#ifndef _INC_FLTINTRN
#define _INC_FLTINTRN

#include "cv.h"

#ifdef __cplusplus
extern "C" {
#endif

/* what stands in the table without floating point, and what fills it in (crt0fp.c, fpinit.c) */
void __cdecl _fptrap(void);
void __cdecl _cfltcvt_init(void);
void __cdecl _fpmath(void);
void __cdecl _fpclear(void);

typedef void (*PFV)(void);
extern PFV _cfltcvt_tab[6];             /* cmiscdat.c */

typedef void (*PF0)(DOUBLE *, char *, int, int, int);
typedef void (*PF1)(char *);
typedef void (*PF3)(char *);

#define _cfltcvt(a,b,c,d,e) (*((PF0)_cfltcvt_tab[0]))(a,b,c,d,e)
#define _cropzeros(a)       (*((PF1)_cfltcvt_tab[1]))(a)
#define _forcdecpt(a)       (*((PF3)_cfltcvt_tab[3]))(a)

#ifdef __cplusplus
}
#endif

#endif
